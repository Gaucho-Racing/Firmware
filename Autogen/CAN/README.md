# CANfigurator

#### By Aarnav, Caroline, Kartik, Nandini

## Source of Truth: The DBCs

The CAN spec lives in `DBC/`, one DBC per bus: `GRCAN_Primary.dbc`, `GRCAN_Data.dbc`, `GRCAN_Charger.dbc` and `GRCAN_Testing.dbc`. Testing has no messages yet. Edit them with a DBC editor or by hand. Nothing generates them.

Everything else is generated from them:

```
DBC/*.dbc -> Parser/GRCANparser.py -> grcan spec -> Parser/GRCANheaders.py -> Inc/*.h
                                                 -> Parser/spec_gen.go
```

### Conventions

- Each route is its own `BO_` frame, named `<Sender>_<Message>_to_<Receiver>` and at most 32 characters. All frames of one message share its layout.
- A GR message's CAN ID is `sender GR ID << 20 | MSG ID << 8 | receiver GR ID`. IDs above `0x7FF` are extended and set `VFrameFormat`.
- A frame's receiver is the receiver on its signals. A GR frame with no signals, like Heartbeat, takes it from its CAN ID instead.
- Floating-point signals are marked with `SIG_VALTYPE_` (`1` = float, `2` = double).
- Text is one 8-bit unsigned signal per character, marked `GRValueType` `ASCII`. There is no terminator: a shorter frame carries fewer characters.
- Mux is not supported.
- Custom attributes hold what plain DBC can't:

| Attribute     | Set on       | Meaning                                                     |
| ------------- | ------------ | ----------------------------------------------------------- |
| `DBName`      | file         | Bus name                                                    |
| `GRBusID`     | file         | Bus ID                                                      |
| `GRID`        | `BU_` node   | GR ID. Third-party nodes have `0`                           |
| `GRMsgName`   | `BO_` frame  | Message name, the same on every frame of one message        |
| `GRMsgID`     | `BO_` frame  | MSG ID for GR messages, `-1` for third-party messages       |
| `GRValueType` | `SG_` signal | `ASCII` for a text character, else `Number` (the default)   |

When you add a frame, set `GRMsgName`, and `GRMsgID` if it's a GR message. When you add a node, set `GRID`.

The full set of rules the parser checks is in [`grcan/README.md`](grcan/README.md).

### Not in the DBCs

- IMD isolation info, voltage, IT-system, request and response. They have no length or signals.
- `mag_status` in Suspension IMU Mag Data. It sits past the end of the 24-byte frame.

---

## Workflow: How to Apply Changes

1. Make the change in the DBC in `DBC/`.
2. Commit and push to GitHub.
3. The Autogen workflow runs on every pull request that touches `Autogen/`. It checks the DBCs, regenerates `Inc/*.h`, `Test/Inc/*.h` and `Parser/spec_gen.go`, formats the headers, and commits them to your branch.
4. Pull the latest changes to get the updated headers locally.

If a DBC breaks a rule, the workflow fails with the file and frame, for example `GRCAN_Charger.dbc: EM_EM_Temp_to_ACU: mux is not supported`, and nothing is written.

To run it locally instead:

```
pip install -r Autogen/CAN/Parser/requirements.txt
make -C Autogen/CAN
clang-format -i Autogen/CAN/Inc/*.h Autogen/CAN/Test/Inc/*.h
```

### Tests

The tests run with the rest of ctest (`HOOTLTest` preset). Each `Test/Src/*_compilation_test.c` checks that a header in `Inc/` compiles.

`autogen_can_msg_layout_test.c` checks the struct layouts. `Test/DBC/GRCAN_Layouts.dbc` has one message for each kind of layout the generator handles, and `make` generates its headers into `Test/Inc/`. The test packs random values into each frame by hand, copies the frame into its struct, and checks every field. If you change how structs are laid out, add a message to that DBC and a check to the test.

---

## The Generators

Both scripts live in `Parser/`.

- **`GRCANparser.py`** loads every DBC with cantools, checks it against the rules in `grcan/README.md`, and returns the spec. Run on its own, it writes the spec to `spec_gen.go`.
- **`GRCANheaders.py`** reads only that spec and writes the C headers.

| Header              | Contents                                                                          |
| ------------------- | --------------------------------------------------------------------------------- |
| `GRCAN_BUS_ID.h`    | Every bus, by bus ID                                                              |
| `GRCAN_NODE_ID.h`   | Every GR node, by GR ID. Third-party nodes have no GR ID, so they're left out    |
| `GRCAN_CUSTOM_ID.h` | The CAN ID of every third-party message, by name                                  |
| `GRCAN_MSG_ID.h`    | The MSG ID of every GR message, by MSG ID                                         |
| `GRCAN_MSG_DATA.h`  | One struct per GR message, by MSG ID                                              |

### How a Message Becomes a Struct

- Messages with no data (Heartbeat) or only text (Debug) have no struct.
- Signals that start in the same byte share one field, like bit flags. Its name is their names joined, in lowercase snake case (`forward_ac_i_code_regen_ac_i_code`). A name that would start with a digit gets a leading `_` (`_20v_voltage`).
- Each field is unsigned and just wide enough to hold its bits: `uint8_t`, `uint16_t`, `uint32_t` or `uint64_t`. Fields hold the raw bits. Apply the DBC's factor and offset yourself.
- Signals that run into each other's bytes, like a 12-bit current followed by flags, can't be whole-byte fields. Each becomes an `unsigned int` bit-field instead, and must be 32 bits or less. So does a field that would run past the next field or the frame, like 24 bits at byte 5 of 8.
- Each field's comment is its signals' DBC comments, followed by `(Byte N)`, or `(Bits N-M)` for a bit-field.
- A Cell Data message, made only of `Cell_<n>_Voltage` and `Cell_<n>_Temp`, becomes `cells[n]` of `{voltage, temperature}`.
- Unused bytes between fields and at the end of the frame are `reserved` fields, so every field sits where the frame has it.
- Structs are packed (`GRCAN_PACKED`), so the compiler adds no padding, and each has a `_Static_assert` that `sizeof()` matches the frame. Bit-fields are laid out lowest bit first, like the DBCs, on GCC and Clang. MinGW needs `gcc_struct` for that, which `GRCAN_PACKED` adds.
