// Auto-generated CAN Message IDs
#ifndef CAN_MSG_IDS_H
#define CAN_MSG_IDS_H

typedef enum {
	GRCAN_FLAGS = 0x001,
	GRCAN_SHARED_BYTE = 0x002,
	GRCAN_PACKED_12 = 0x003,
	GRCAN_ODD_FIELD = 0x004,
	GRCAN_GAPS = 0x005,
	GRCAN_UNALIGNED = 0x006,
	GRCAN_SIGNED = 0x007,
	GRCAN_WIDE = 0x008,
	GRCAN_TEXT = 0x009,
	GRCAN_HEARTBEAT = 0x00A,
	/** Not a message. Keeps GRCAN_MSG_ID wide enough for any 12-bit MSG ID under -fshort-enums */
	GRCAN_UNUSED = 0xFFF,
} GRCAN_MSG_ID;

#endif // CAN_MSG_IDS_H
