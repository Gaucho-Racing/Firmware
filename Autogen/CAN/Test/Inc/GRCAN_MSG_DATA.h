/* Auto-generated header file */
#ifndef GRCAN_MESSAGES_H
#define GRCAN_MESSAGES_H

#include <stdint.h>

#if defined(__MINGW32__)
#define GRCAN_PACKED __attribute__((packed, gcc_struct))
#else
#define GRCAN_PACKED __attribute__((packed))
#endif

/** Flags */
typedef struct GRCAN_PACKED {
	/** Flag_A (Bit 0) */
	unsigned int flag_a : 1;
	/** Flag_B (Bit 1) */
	unsigned int flag_b : 1;
	unsigned int : 6;
	/** Byte 1 (Byte 1) */
	uint8_t level;
} GRCAN_FLAGS_MSG;
_Static_assert(sizeof(GRCAN_FLAGS_MSG) == 2, "GRCAN_FLAGS_MSG must match its 2-byte frame");

/** Shared Byte */
typedef struct GRCAN_PACKED {
	/** Current_1 (Bits 0-11) */
	unsigned int current_1 : 12;
	/** Good_1 (Bit 12) */
	unsigned int good_1 : 1;
	/** Fault_1 (Bit 13) */
	unsigned int fault_1 : 1;
	/** Enabled_1 (Bit 14) */
	unsigned int enabled_1 : 1;
	unsigned int : 1;
	/** Current_2 (Bits 16-27) */
	unsigned int current_2 : 12;
	/** Good_2 (Bit 28) */
	unsigned int good_2 : 1;
	unsigned int : 3;
} GRCAN_SHARED_BYTE_MSG;
_Static_assert(sizeof(GRCAN_SHARED_BYTE_MSG) == 4, "GRCAN_SHARED_BYTE_MSG must match its 4-byte frame");

/** Packed 12 */
typedef struct GRCAN_PACKED {
	/** A (Bits 0-11) */
	unsigned int a : 12;
	/** B (Bits 12-23) */
	unsigned int b : 12;
	/** C (Bits 24-35) */
	unsigned int c : 12;
	/** D (Bits 36-47) */
	unsigned int d : 12;
} GRCAN_PACKED_12_MSG;
_Static_assert(sizeof(GRCAN_PACKED_12_MSG) == 6, "GRCAN_PACKED_12_MSG must match its 6-byte frame");

/** Odd Field */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint32_t altitude;
	/** Byte 4 (Byte 4) */
	uint8_t count;
	/** Fix (Bits 40-44) */
	unsigned int fix : 5;
	/** Status (Bits 45-63) */
	unsigned int status : 19;
} GRCAN_ODD_FIELD_MSG;
_Static_assert(sizeof(GRCAN_ODD_FIELD_MSG) == 8, "GRCAN_ODD_FIELD_MSG must match its 8-byte frame");

/** Gaps */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint8_t u;
	/** Reserved (Byte 1) */
	uint8_t reserved;
	/** Byte 2 (Byte 2) */
	uint8_t v;
	/** Reserved (Byte 3) */
	uint8_t reserved_1;
	/** Byte 4 (Byte 4) */
	uint8_t w;
	/** Reserved (Byte 5) */
	uint8_t reserved_2;
} GRCAN_GAPS_MSG;
_Static_assert(sizeof(GRCAN_GAPS_MSG) == 6, "GRCAN_GAPS_MSG must match its 6-byte frame");

/** Unaligned */
typedef struct GRCAN_PACKED {
	/** Reserved (Byte 0) */
	uint8_t reserved;
	/** Byte 1 (Byte 1) */
	uint16_t a;
	/** Byte 3 (Byte 3) */
	uint8_t b;
	/** Reserved (Byte 4) */
	uint8_t reserved_1;
} GRCAN_UNALIGNED_MSG;
_Static_assert(sizeof(GRCAN_UNALIGNED_MSG) == 5, "GRCAN_UNALIGNED_MSG must match its 5-byte frame");

/** Signed */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint16_t s;
	/** Byte 2 (Byte 2) */
	uint8_t t;
} GRCAN_SIGNED_MSG;
_Static_assert(sizeof(GRCAN_SIGNED_MSG) == 3, "GRCAN_SIGNED_MSG must match its 3-byte frame");

/** Wide */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint64_t lat;
} GRCAN_WIDE_MSG;
_Static_assert(sizeof(GRCAN_WIDE_MSG) == 8, "GRCAN_WIDE_MSG must match its 8-byte frame");

#endif
