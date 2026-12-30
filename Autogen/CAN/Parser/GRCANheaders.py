# bus_id()     GRCAN_BUS_ID.h: every bus, by ID
# node_id()    GRCAN_NODE_ID.h: every GR node, by GRID. Third-party nodes have no GRID, so they're left out
# custom_id()  GRCAN_CUSTOM_ID.h: the CAN ID of every third-party message, by name
# msg_id()     GRCAN_MSG_ID.h: the MSG ID of every GR message, by MSG ID, then GRCAN_UNUSED to keep the enum 12 bits wide
# msg_data()   GRCAN_MSG_DATA.h: one packed struct per GR message, by MSG ID. Messages with no data or only text are left out
# msg_struct() renders one message's struct, and a _Static_assert that it's as big as the frame
# layout()     lays a message out as struct fields
# units()      groups signals that share a byte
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
import sys
from pathlib import Path

import GRCANparser as P
from GRCANparser import check, validate

INC_DIR = Path(__file__).resolve().parents[1] / "Inc"
MSG_ID_MAX = 0xFFF  # MSG IDs are 12 bits
CELL = re.compile(r"Cell_(\d+)_(Voltage|Temp)")
# packed, so no field moves and sizeof() is the frame length. MinGW lays bit-fields out like MSVC unless told gcc_struct
PACKED = """#if defined(__MINGW32__)
#define GRCAN_PACKED __attribute__((packed, gcc_struct))
#else
#define GRCAN_PACKED __attribute__((packed))
#endif

"""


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
        if has_struct(message)
    )
    return f"/* Auto-generated header file */\n#ifndef GRCAN_MESSAGES_H\n#define GRCAN_MESSAGES_H\n\n#include <stdint.h>\n\n{PACKED}{structs}#endif\n"


def has_struct(message):  # Heartbeat has no data, and Debug only holds text
    return any(s["Type"] != P.ValueType.ASCII for s in message["Signals"].values())


def msg_struct(name, message):
    struct = f"GRCAN_{name.upper()}_MSG"
    body = ""
    for field in layout(name, message):
        if field["Decl"] is None:  # a cell, already declared by cells[]
            continue
        body += f"\t{doc(field['Comment'])}\n" if field["Comment"] else ""
        body += f"\t{field['Decl']};\n"
    length = message["Length"]
    return (
        f'{doc(name.replace("_", " "))}\ntypedef struct GRCAN_PACKED {{\n{body}}} {struct};\n'
        f'_Static_assert(sizeof({struct}) == {length}, "{struct} must match its {length}-byte frame");\n\n'
    )


def layout(name, message):
    """The struct's fields, in order. Each is a dict:
    Decl:    the C declaration
    Comment: its doc comment, or ''
    Access:  how to read it, like 'brake_f' or 'cells[3].voltage'. None for padding
    Signals: (signal name, bit offset in the field) for each signal it holds
    """
    cells = cell_count(name, message["Signals"])
    if cells:
        first = min(int(CELL.fullmatch(n)[1]) for n in message["Signals"])
        return [
            {
                "Decl": f"struct {{\n\t\tuint8_t voltage;\n\t\tuint8_t temperature;\n\t}} cells[{cells}]",
                "Comment": "",
                "Access": None,
                "Signals": [],
            }
        ] + [
            {
                "Decl": None,
                "Comment": "",
                "Access": f"cells[{i}].{member}",
                "Signals": [(f"Cell_{first + i}_{field}", 0)],
            }
            for i in range(cells)
            for member, field in (("voltage", "Voltage"), ("temperature", "Temp"))
        ]

    fields, seen, end = [], set(), 0
    groups = units(message["Signals"])
    for index, unit in enumerate(groups):
        byte = unit[0][1]["StartBit"] // 8
        fields += padding(end, byte, seen)
        bits = max(s["StartBit"] + s["Length"] for _, s in unit) - byte * 8
        size = int(c_type(bits)[4:-2]) // 8 if bits <= 64 else None
        limit = (
            groups[index + 1][0][1]["StartBit"] // 8
            if index + 1 < len(groups)
            else message["Length"]
        )
        same_byte = all(s["StartBit"] // 8 == byte for _, s in unit)
        if same_byte and size and byte + size <= limit:
            # one raw field, like bit flags in a byte
            field = unique(c_name("_".join(n for n, _ in unit)), seen)
            comment = " ".join(s["Comment"] for _, s in unit if s["Comment"])
            fields.append(
                {
                    "Decl": f"{c_type(bits)} {field}",
                    "Comment": f"{comment or f'Byte {byte}'} (Byte {byte})",
                    "Access": field,
                    "Signals": [(n, s["StartBit"] - byte * 8) for n, s in unit],
                }
            )
            end = byte + size
            continue

        # signals that cross into each other's bytes: one bit-field each
        cursor = byte * 8
        for sig_name, s in unit:
            fields += gap_bits(s["StartBit"] - cursor)
            check(
                s["Length"] <= 32,
                name,
                f"{sig_name} shares a byte with another signal, so it must be 32 bits or less",
            )
            field = unique(c_name(sig_name), seen)
            first, last = s["StartBit"], s["StartBit"] + s["Length"] - 1
            where = f"Bit {first}" if first == last else f"Bits {first}-{last}"
            fields.append(
                {
                    "Decl": f"unsigned int {field} : {s['Length']}",
                    "Comment": f"{s['Comment'] or sig_name} ({where})",
                    "Access": field,
                    "Signals": [(sig_name, 0)],
                }
            )
            cursor = s["StartBit"] + s["Length"]
        fields += gap_bits(-cursor % 8)  # end on a byte
        end = (cursor + 7) // 8
    check(end <= message["Length"], name, "its fields run past the end of the frame")
    return fields + padding(end, message["Length"], seen)


def units(signals):  # signals sorted by start, grouped while they share a byte
    groups = []
    for sig_name, s in sorted(
        signals.items(), key=lambda item: (item[1]["StartBit"], item[0])
    ):
        if groups:
            last_byte = (
                max(o["StartBit"] + o["Length"] for _, o in groups[-1]) - 1
            ) // 8
            if s["StartBit"] // 8 <= last_byte:
                groups[-1].append((sig_name, s))
                continue
        groups.append([(sig_name, s)])
    return groups


def gap_bits(bits):  # unnamed bit-fields skip unused bits
    return [
        {
            "Decl": f"unsigned int : {min(bits - done, 32)}",
            "Comment": "",
            "Access": None,
            "Signals": [],
        }
        for done in range(0, bits, 32)
    ]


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
):  # reserved bytes up to `length`, so every field sits where the frame has it
    gap = length - end
    if gap <= 0:
        return []
    field = unique("reserved", seen)
    if gap in (1, 2, 4, 8) and end % gap == 0:
        decl = f"{c_type(gap * 8)} {field}"
    else:
        decl = f"uint8_t {field}[{gap}]"
    return [
        {
            "Decl": decl,
            "Comment": f"Reserved (Byte {end})",
            "Access": None,
            "Signals": [],
        }
    ]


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


# GRCANheaders.py [DBC dir] [header dir], DBC/ and Inc/ by default
if __name__ == "__main__":
    dbc_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else P.DBC_DIR
    inc_dir = Path(sys.argv[2]) if len(sys.argv) > 2 else INC_DIR
    spec = validate(dbc_dir)
    for file, render in [
        ("GRCAN_BUS_ID.h", bus_id),
        ("GRCAN_NODE_ID.h", node_id),
        ("GRCAN_CUSTOM_ID.h", custom_id),
        ("GRCAN_MSG_ID.h", msg_id),
        ("GRCAN_MSG_DATA.h", msg_data),
    ]:
        (inc_dir / file).write_text(render(spec))
