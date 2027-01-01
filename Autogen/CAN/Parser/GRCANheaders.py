# bus_id()     GRCAN_BUS_ID.h: every bus, by ID
# node_id()    GRCAN_NODE_ID.h: every GR node, by GRID. Third-party nodes have no GRID, so they're left out
# custom_id()  GRCAN_CUSTOM_ID.h: the CAN ID of every third-party message, by name
# msg_id()     GRCAN_MSG_ID.h: the MSG ID of every GR message, by MSG ID, then GRCAN_UNUSED to keep the enum 12 bits wide
# msg_data()   GRCAN_MSG_DATA.h: one struct per GR message, by MSG ID. Debug messages hold text, so they're left out
# msg_struct() renders one message's struct. Signals that start in the same byte share one field
# cell_count() tells how many cells a Cell Data message holds, and checks they're packed as an array
# unique()     makes a field name unique within its struct
# enum()       renders a header that holds one C enum
# doc()        renders a doc comment
# c_name()     turns a DBC name into a lower_snake_case C name
# c_type()     picks the smallest unsigned C type that holds a number of bits
#
# Reads only the spec from GRCANparser.validate() and relies only on grcan/README.md.
# Every list is sorted, so the output never depends on the order of the DBCs.

import re
from collections import defaultdict
from pathlib import Path

from GRCANparser import check, validate

INC_DIR = Path(__file__).resolve().parents[1] / "Inc"
MSG_ID_MAX = 0xFFF  # MSG IDs are 12 bits
DEBUG = re.compile(r"Debug(_2_0|_FD)?")
CELL = re.compile(r"Cell_(\d+)_(Voltage|Temp)")


def bus_id(spec):
    entries = []
    for name, bus in sorted(
        spec["Buses"].items(), key=lambda item: (item[1]["ID"], item[0])
    ):
        entries += [doc(bus["Comment"])] if bus["Comment"] else []
        entries.append(f'GRCAN_BUS_{name.upper()} = {bus["ID"]},')
    return enum(
        "Bus ID enum header",
        "GRCAN_BUS_ID_H",
        "GRCAN_BUS_ID",
        entries,
        "/** GR CAN Bus IDs */\n",
    )


def node_id(spec):
    gr_nodes = sorted(
        (node["GRID"], name)
        for name, node in spec["Nodes"].items()
        if node["GRID"] is not None
    )
    return enum(
        "GR ID enum header",
        "GR_IDS_H",
        "GRCAN_NODE_ID",
        [f"GRCAN_{name} = 0x{grid:02X}," for grid, name in gr_nodes],
    )


def custom_id(spec):
    entries = []
    for name, message in sorted(spec["Messages"].items()):
        if message["MsgID"] is None:
            can_ids = {route["CANID"] for route in message["Routes"]}
            check(
                len(can_ids) == 1,
                name,
                "a third-party message needs the same CAN ID on every route",
            )
            entries.append(f"{name.upper()}_CAN_ID = 0x{can_ids.pop():X},")
    return enum("Custom CAN ID header", "CUSTOM_CAN_ID_H", "GRCAN_CUSTOM_ID", entries)


def msg_id(spec):
    gr_messages = sorted(
        (message["MsgID"], name)
        for name, message in spec["Messages"].items()
        if message["MsgID"] is not None
    )
    entries = [
        f"GRCAN_{name.upper()} = 0x{msg_id:03X}," for msg_id, name in gr_messages
    ]
    check(
        all(msg_id != MSG_ID_MAX for msg_id, _ in gr_messages),
        f"0x{MSG_ID_MAX:03X}",
        "this MSG ID is reserved for GRCAN_UNUSED",
    )
    # Firmware builds with -fshort-enums and stores MSG IDs in 12-bit fields (CubeCAN_Identifier), so the enum must reach 0xFFF
    entries += [
        doc(
            "Not a message. Keeps GRCAN_MSG_ID wide enough for any 12-bit MSG ID under -fshort-enums"
        ),
        f"GRCAN_UNUSED = 0x{MSG_ID_MAX:03X},",
    ]
    return enum("CAN Message IDs", "CAN_MSG_IDS_H", "GRCAN_MSG_ID", entries)


def msg_data(spec):
    gr_messages = sorted(
        (message["MsgID"], name, message)
        for name, message in spec["Messages"].items()
        if message["MsgID"] is not None
    )
    structs = "".join(
        msg_struct(name, message)
        for _, name, message in gr_messages
        if not DEBUG.fullmatch(name)
    )
    return f"/* Auto-generated header file */\n#ifndef GRCAN_MESSAGES_H\n#define GRCAN_MESSAGES_H\n\n#include <stdint.h>\n\n{structs}#endif\n"


def msg_struct(name, message):
    cells = cell_count(name, message["Signals"])
    if cells:
        body = f"\tstruct {{\n\t\tuint8_t voltage;\n\t\tuint8_t temperature;\n\t}} cells[{cells}];\n"
    else:
        by_byte = defaultdict(
            list
        )  # signals that start in the same byte share one field, like bit flags
        for sig_name, s in sorted(
            message["Signals"].items(), key=lambda item: (item[1]["StartBit"], item[0])
        ):
            by_byte[s["StartBit"] // 8].append((sig_name, s))

        body, seen, end = "", set(), 0
        for byte, group in sorted(by_byte.items()):
            field = unique(c_name("_".join(sig_name for sig_name, _ in group)), seen)
            bits = max(s["StartBit"] + s["Length"] for _, s in group) - byte * 8
            check(
                byte >= end and bits <= 64,
                name,
                f"{field} overlaps the field before it or is wider than 64 bits",
            )
            ctype = c_type(bits)
            comment = (
                " ".join(s["Comment"] for _, s in group if s["Comment"])
                or f"Byte {byte}"
            )
            body += f'\t{doc(f"{comment} (Byte {byte})")}\n\t{ctype} {field};\n'
            end = byte + int(ctype[4:-2]) // 8
        body += padding(end, message["Length"], seen)

    return f'{doc(name.replace("_", " "))}\ntypedef struct {{\n{body}}} GRCAN_{name.upper()}_MSG;\n\n'


def cell_count(
    name, signals
):  # a Cell Data message is Cell_<n>_Voltage, Cell_<n>_Temp, packed byte after byte
    if "Cell_Data" not in name:
        return 0
    matches = [CELL.fullmatch(sig_name) for sig_name in signals]
    check(
        matches and all(matches) and len(matches) % 2 == 0,
        name,
        "a Cell Data message may only hold Cell_<n>_Voltage and Cell_<n>_Temp",
    )
    first = min(
        int(match[1]) for match in matches
    )  # cells are numbered across messages, so Cell Data 2 starts at Cell_32
    for slot in range(len(signals) // 2):
        for offset, field in enumerate(("Voltage", "Temp")):
            s = signals.get(f"Cell_{first + slot}_{field}")
            check(
                s is not None
                and s["Length"] == 8
                and s["StartBit"] == slot * 16 + offset * 8,
                name,
                f"Cell_{first + slot}_{field} is missing or not packed as an array",
            )
    return len(signals) // 2


def padding(
    end, length, seen
):  # fills the rest of the frame, so firmware can check sizeof() against the frame length
    gap = length - end
    if gap <= 0:
        return ""
    field = unique("reserved", seen)
    comment = f'\t{doc(f"Reserved (Byte {end})")}\n'
    if gap in (1, 2, 4, 8) and end % gap == 0:
        return f"{comment}\t{c_type(gap * 8)} {field};\n"
    return f"{comment}\tuint8_t {field}[{gap}];\n"


def unique(field, seen):  # a repeated name gets _1, _2, ... like the Perl parser did
    candidate, index = field, 0
    while candidate in seen:
        index += 1
        candidate = f"{field}_{index}"
    seen.add(candidate)
    return candidate


def enum(banner, guard, name, entries, preamble=""):
    body = "".join(f"\t{entry}\n" for entry in entries)
    return f"// Auto-generated {banner}\n#ifndef {guard}\n#define {guard}\n\n{preamble}typedef enum {{\n{body}}} {name};\n\n#endif // {guard}\n"


def doc(comment):
    return "/** " + comment.replace("*/", "* /") + " */"


def c_name(name):  # lower_snake_case, with a leading _ if it would start with a digit
    field = re.sub(r"[^a-z0-9]+", "_", name.lower()).strip("_") or "unknown_field"
    return "_" + field if field[0].isdigit() else field


def c_type(bits):  # fields hold the raw bits, so they're always unsigned
    return next(f"uint{size}_t" for size in (8, 16, 32, 64) if bits <= size)


if __name__ == "__main__":
    spec = validate()
    for file, render in [
        ("GRCAN_BUS_ID.h", bus_id),
        ("GRCAN_NODE_ID.h", node_id),
        ("GRCAN_CUSTOM_ID.h", custom_id),
        ("GRCAN_MSG_ID.h", msg_id),
        ("GRCAN_MSG_DATA.h", msg_data),
    ]:
        (INC_DIR / file).write_text(render(spec))
