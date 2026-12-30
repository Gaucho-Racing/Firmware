/**
 * @file GRCAN_MSG_DATA.h
 * @brief Gaucho Racing GR27 CAN Message Wire-Format Structures.
 *
 * Target toolchain: GNU C11 (`arm-none-eabi-gcc` on STM32G4/H5, host `gcc` for HOOTL).
 * Uses `<stdint.h>` types and `__extension__ struct __attribute__((packed))` inside
 * anonymous unions so every sub-byte / 12-bit signal is accessible both as a named
 * bitfield AND as its raw wire byte/word with zero `-Wpedantic` warnings.
 *
 * Wire-format invariants:
 * - **Endianness**: All Gaucho Racing GR27 native multi-byte fields are Little-Endian
 *   (Intel byte order), matching ARM Cortex-M and x86_64 HOOTL.
 * - **Bit ordering**: Bitfields are declared LSB-first within each byte/word (first
 *   declared bitfield occupies hardware bit 0 = `0x01`), matching `initcanspec27`.
 *   Note that `bitManipulations.h` (`GETBIT`/`GETBITS`/`SetBitInByte`) uses
 *   MSB-first indexing (bit index `0` = `0x80` = hardware bit `7`), so hardware
 *   bit `b` corresponds to `GETBIT(byte, 7 - b)`.
 * - **Zero silent padding**: Every struct uses `__attribute__((packed))` and is
 *   checked at compile time via `_Static_assert(sizeof(...) == N, ...)`.
 *
 * Sections:
 * - **Section 1**: Gaucho Racing GR27 native CAN payloads (`0x000..0x06A`).
 * - **Section 2**: Verified third-party vendor CAN payloads (DTI HV-500 CAN2 V2.3,
 *   2026 FSAE EV Energy Meter, Elcon HK-LF-540-14 Charger, Bender iso175 IMD,
 *   and Inertial Sense IG-2-IMX-5 classic CAN 2.0B payloads).
 */

#ifndef GRCAN_MSG_DATA_H
#define GRCAN_MSG_DATA_H

#include <stdint.h>

/* ============================================================================
 * SECTION 1: GAUCHO RACING GR27 NATIVE CAN PAYLOADS (Little-Endian / Intel)
 * ============================================================================ */

/* ----------------------------------------------------------------------------
 * 0x000..0x002: System / Diagnostic Messages
 * ---------------------------------------------------------------------------- */

/** Maximum payload length of Debug 2.0B (spec L17 byte range 0-7 = 8 bytes). */
#define GRCAN_DEBUG_2_0B_MAX_LEN 8U

/** Debug 2.0B (`0x000`, ANY -> DEBUG, Primary/Charging, 0-8 bytes non-null-terminated ASCII). */
typedef struct __attribute__((packed)) {
	char data[GRCAN_DEBUG_2_0B_MAX_LEN];
} GRCAN_DEBUG_2_0B_MSG;
_Static_assert(sizeof(GRCAN_DEBUG_2_0B_MSG) == 8U, "GRCAN_DEBUG_2_0B_MSG must be 8 bytes");

/** Maximum payload length of Debug FEFF (spec L18 byte range 0-63 = 64 bytes). */
#define GRCAN_DEBUG_FEFF_MAX_LEN 64U

/** Debug FEFF (`0x001`, ANY -> DEBUG, Data CAN FD, 0-64 bytes non-null-terminated ASCII). */
typedef struct __attribute__((packed)) {
	char data[GRCAN_DEBUG_FEFF_MAX_LEN];
} GRCAN_DEBUG_FEFF_MSG;
_Static_assert(sizeof(GRCAN_DEBUG_FEFF_MSG) == 64U, "GRCAN_DEBUG_FEFF_MSG must be 64 bytes");

/**
 * Heartbeat (`0x002`, ANY -> DEBUG, All buses, 0-byte empty payload).
 * ISO C11 forbids empty structs; transmit with size = `GRCAN_HEARTBEAT_MSG_LEN` (`0U`).
 * @note `CubeCAN_Private_Send()` rejects `data == NULL` even when `size == 0`; pass any
 *       non-NULL dummy pointer with `size = 0U`.
 */
#define GRCAN_HEARTBEAT_MSG_LEN 0U

/* ----------------------------------------------------------------------------
 * 0x003..0x005: ECU Primary Status Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief ECU Status 1 (`GRCAN_ECU_STATUS_1 = 0x003`).
 * @details Bus: Primary | Route: ECU -> ALL | DLC: 8 bytes | Little-Endian.
 * @note `power_level` valid raw range is `0..12` (50..350 A via `25*x + 50`), and
 *       Bytes 2-7 follow the contiguous 64-bit layout matching the Byte column.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7): One-hot ECU state flags. */
	union {
		uint8_t ecu_state;
		__extension__ struct __attribute__((packed)) {
			uint8_t glv_off            : 1; /**< Bit 0: GLV Off state (bool). */
			uint8_t glv_on             : 1; /**< Bit 1: GLV On state (bool). */
			uint8_t precharge_engaged  : 1; /**< Bit 2: Precharge Engaged state (bool). */
			uint8_t precharge_complete : 1; /**< Bit 3: Precharge Complete state (bool). */
			uint8_t drive_active       : 1; /**< Bit 4: Drive Active state (bool). */
			uint8_t ts_discharge       : 1; /**< Bit 5: TS Discharge state (bool). */
			uint8_t ecu_state_reserved : 2; /**< Bits 6-7: Reserved (0). */
		};
	};
	/** Byte 1 (Bits 8-15): Max inverter forward and regen current levels. */
	union {
		uint8_t power_regen_level;
		__extension__ struct __attribute__((packed)) {
			uint8_t power_level : 4; /**< Bits 8-11 (u4): Forward current | Raw: 0..12 | Scaled: 50..350 A | Eq: `25*x + 50`. */
			uint8_t regen_level : 4; /**< Bits 12-15 (u4): Regen current | Raw: 0..8 | Scaled: 0..120 A | Eq: `15*x`. */
		};
	};
	/** Byte 2 (Bits 16-23, u8): Accumulator SoC | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t accumulator_soc;
	/** Byte 3 (Bits 24-31, u8): GLV battery SoC | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t glv_soc;
	/** Bytes 4-5 (Bits 32-47, u16 LE): Absolute vehicle speed | Scaled: 0..655.35 MPH | Eq: `0.01*x`. */
	uint16_t vehicle_speed;
	/** Bytes 6-7 (Bits 48-63, u16 LE): Output terminal TS voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t ts_voltage;
} GRCAN_ECU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_1_MSG) == 8U, "GRCAN_ECU_STATUS_1_MSG must be 8 bytes");

/**
 * @brief ECU Status 2 (`GRCAN_ECU_STATUS_2 = 0x004`).
 * @details Bus: Primary | Route: ECU -> ALL | DLC: 8 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Hottest cell temp | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t max_cell_temp;
	/** Byte 1 (Bits 8-15): Control & safety trip status flags. */
	union {
		uint8_t status_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t traction_control    : 1; /**< Bit 8 (0): Traction control active (bool). */
			uint8_t launch_control      : 1; /**< Bit 9 (1): Launch control active (bool). */
			uint8_t bse_apps_violation  : 1; /**< Bit 10 (2): Throttle blocked via BSE/APPS (bool). */
			uint8_t bms_tripped         : 1; /**< Bit 11 (3): BMS has tripped SDC (bool). */
			uint8_t imd_tripped         : 1; /**< Bit 12 (4): IMD has tripped SDC (bool). */
			uint8_t bspd_tripped        : 1; /**< Bit 13 (5): BSPD has tripped SDC (bool). */
			uint8_t lamp_check          : 1; /**< Bit 14 (6): Boot-only lamp check in progress (bool). */
			uint8_t apps_implausibility : 1; /**< Bit 15 (7): APPS detected as implausible (bool). */
		};
	};
	/** Bytes 2-3 (Bits 16-31, u16 LE): Front-left wheel RPM | Scaled: -3276.8..3276.7 RPM | Eq: `0.1*x - 3276.8`. */
	uint16_t fl_wheel_rpm;
	/** Bytes 4-5 (Bits 32-47, u16 LE): Front-right wheel RPM | Scaled: -3276.8..3276.7 RPM | Eq: `0.1*x - 3276.8`. */
	uint16_t fr_wheel_rpm;
	/** Bytes 6-7 (Bits 48-63, u16 LE): Rear-left wheel RPM | Scaled: -3276.8..3276.7 RPM | Eq: `0.1*x - 3276.8`. */
	uint16_t rl_wheel_rpm;
} GRCAN_ECU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_2_MSG) == 8U, "GRCAN_ECU_STATUS_2_MSG must be 8 bytes");

/**
 * @brief ECU Status 3 (`GRCAN_ECU_STATUS_3 = 0x005`).
 * @details Bus: Primary | Route: ECU -> ALL | DLC: 4 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Rear-right wheel RPM | Scaled: -3276.8..3276.7 RPM | Eq: `0.1*x - 3276.8`. */
	uint16_t rr_wheel_rpm;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Wheel RPM reported by inverter eRPM | Scaled: -3276.8..3276.7 RPM | Eq: `0.1*x - 3276.8`. */
	uint16_t inverter_rpm;
} GRCAN_ECU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_3_MSG) == 4U, "GRCAN_ECU_STATUS_3_MSG must be 4 bytes");

/* ----------------------------------------------------------------------------
 * 0x007..0x011: ACU Status, Control, Config, and Cell Data
 * ---------------------------------------------------------------------------- */

/**
 * @brief ACU Status 1 (`GRCAN_ACU_STATUS_1 = 0x007`).
 * @details Bus: Primary / Charging | Route: ACU -> ALL | DLC: 8 bytes | Little-Endian.
 * @note `ts_voltage` uses `0.01*x` V (reverts GR26 competition `0.1*x` hotfix).
 * @note `accumulator_current` is signed `int16_t` (`-32768..32767` -> `-327.68..327.67 A`
 *       via `0.01*x`, fixing the `u16` data-type typo in `messages.md` L68).
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Sum of all cell voltages | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t accumulator_voltage;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Output terminal TS voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t ts_voltage;
	/** Bytes 4-5 (Bits 32-47, i16 LE): Output current of accumulator | Scaled: -327.68..327.67 A | Eq: `0.01*x`. */
	int16_t accumulator_current;
	/** Byte 6 (Bits 48-55, u8): Accumulator SoC (based on lowest cell) | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t accumulator_soc;
	/** Byte 7 (Bits 56-63, u8): GLV SoC | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t glv_soc;
} GRCAN_ACU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_1_MSG) == 8U, "GRCAN_ACU_STATUS_1_MSG must be 8 bytes");

/**
 * @brief ACU Status 2 (`GRCAN_ACU_STATUS_2 = 0x008`).
 * @details Bus: Primary / Charging | Route: ACU -> ALL | DLC: 7 bytes | Little-Endian.
 * @note Byte 6 (`precharge_latch_flags`) follows `ACU-25/Application/Src/acu.c:489-494`
 *       and `initcanspec27/messages.md:84-88` (LSB-first bits 0..3: Precharge Error,
 *       IR- / Precharge, IR+, Software Latch; bits 4..7 reserved).
 * @warning `ACU-25/Application/Src/acu.c:488-489` had two C bugs to fix when porting:
 *          (1) L488 masked `acu->acu_err_warns & 0xFF` (empty low byte, while `config.h`
 *          defined `ACU_ERR_*` in bits 15..8 MSB-first and omitted Under Current);
 *          (2) L489 wrote `acu->acu_err_warns & ACU_PRECHARGE >> 8` (missing parens).
 *          Also note `GR26.ECU/CANdler.c:138-140` used MSB-first `GETBIT(4..6)`, which
 *          read LSB bits 3..1 and swapped `ir_minus` and `software_latch`.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): 20V GLV voltage | Scaled: 0..25.5 V | Eq: `0.1*x`. */
	uint8_t voltage_20v;
	/** Byte 1 (Bits 8-15, u8): 12V supply voltage | Scaled: 0..25.5 V | Eq: `0.1*x`. */
	uint8_t voltage_12v;
	/** Byte 2 (Bits 16-23, u8): SDC voltage before ACU latch | Scaled: 0..25.5 V | Eq: `0.1*x`. */
	uint8_t sdc_voltage;
	/** Byte 3 (Bits 24-31, u8): Lowest cell voltage | Scaled: 2.00..4.55 V | Eq: `0.01*x + 2`. */
	uint8_t min_cell_voltage;
	/** Byte 4 (Bits 32-39, u8): Hottest cell temp | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t max_cell_temp;
	/** Byte 5 (Bits 40-47): ACU error & warning flags. */
	union {
		uint8_t status_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t over_temp_error        : 1; /**< Bit 40 (0): Over temp (>60 deg C). */
			uint8_t over_voltage_error     : 1; /**< Bit 41 (1): Over voltage (>4.2 V/cell). */
			uint8_t under_voltage_error    : 1; /**< Bit 42 (2): Under voltage (<2.5 V/cell). */
			uint8_t over_current_error     : 1; /**< Bit 43 (3): Over current (discharge). */
			uint8_t under_current_error    : 1; /**< Bit 44 (4): Under current (charging). */
			uint8_t under_voltage_20v_warn : 1; /**< Bit 45 (5): 20V GLV too low (<15 V). */
			uint8_t under_voltage_12v_warn : 1; /**< Bit 46 (6): 12V GLV too low (<10 V). */
			uint8_t under_voltage_sdc_warn : 1; /**< Bit 47 (7): SDC too low (<9 V). */
		};
	};
	/** Byte 6 (Bits 48-55): Precharge, AIR contactor, and software latch flags (per ACU-25). */
	union {
		uint8_t precharge_latch_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t precharge_error    : 1; /**< Bit 48 (0): Precharge timed out (bool). */
			uint8_t ir_minus_precharge : 1; /**< Bit 49 (1): IR- / Precharge state (0: Open, 1: Closed). */
			uint8_t ir_plus_state      : 1; /**< Bit 50 (2): IR+ state (0: Open, 1: Closed). */
			uint8_t software_latch     : 1; /**< Bit 51 (3): Software latch (0: Open, 1: Closed). */
			uint8_t precharge_reserved : 4; /**< Bits 52-55 (4-7): Reserved (0). */
		};
	};
} GRCAN_ACU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_2_MSG) == 7U, "GRCAN_ACU_STATUS_2_MSG must be 7 bytes");

/**
 * @brief ACU Status 3 (`GRCAN_ACU_STATUS_3 = 0x009`).
 * @details Bus: Primary / Charging | Route: ACU -> ALL | DLC: 8 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): 600V HV input voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t hv_input_voltage;
	/** Bytes 2-3 (Bits 16-31, u16 LE): 20V HV output voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t hv_output_voltage;
	/** Bytes 4-5 (Bits 32-47, u16 LE): 600V HV input current | Scaled: 0..65.535 A | Eq: `0.001*x`. */
	uint16_t hv_input_current;
	/** Bytes 6-7 (Bits 48-63, u16 LE): 20V HV output current | Scaled: 0..65.535 A | Eq: `0.001*x`. */
	uint16_t hv_output_current;
} GRCAN_ACU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_3_MSG) == 8U, "GRCAN_ACU_STATUS_3_MSG must be 8 bytes");

/**
 * @brief ACU Precharge (`GRCAN_ACU_PRECHARGE = 0x00A`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU (spec typo: ACU->ALL) | DLC: 1 byte.
 */
typedef struct __attribute__((packed)) {
	union {
		uint8_t raw;
		__extension__ struct __attribute__((packed)) {
			uint8_t set_ts_active : 1; /**< Bit 0: 0 = shutdown, 1 = go TS active/precharge. */
			uint8_t reserved      : 7; /**< Bits 1-7: Reserved (0). */
		};
	};
} GRCAN_ACU_PRECHARGE_MSG;
_Static_assert(sizeof(GRCAN_ACU_PRECHARGE_MSG) == 1U, "GRCAN_ACU_PRECHARGE_MSG must be 1 byte");

/**
 * @brief ACU Config Charge Parameters (`GRCAN_ACU_CONFIG_CHG_PARAMS = 0x00B`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU (spec typo: ACU->ALL) | DLC: 4 bytes.
 * @warning `ACU-25/acu.c:338-339` decoded these with `0.1*x` instead of spec `0.01*x`.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Target charging voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t charge_voltage;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Target charging current | Scaled: 0..655.35 A | Eq: `0.01*x`. */
	uint16_t charge_current;
} GRCAN_ACU_CONFIG_CHG_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_CHG_PARAMS_MSG) == 4U, "GRCAN_ACU_CONFIG_CHG_PARAMS_MSG must be 4 bytes");

/**
 * @brief ACU Config Operation Parameters (`GRCAN_ACU_CONFIG_OP_PARAMS = 0x00C`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU (spec typo: ACU->ALL) | DLC: 2 bytes.
 * @warning `ACU-25/acu.c:342-343` decoded two `uint16_t` (4B) instead of two `uint8_t` (2B).
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Minimum cell voltage shutdown threshold | Scaled: 2.00..4.55 V | Eq: `0.01*x + 2`. */
	uint8_t min_cell_voltage;
	/** Byte 1 (Bits 8-15, u8): Maximum cell temp shutdown threshold | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t max_cell_temp;
} GRCAN_ACU_CONFIG_OP_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_OP_PARAMS_MSG) == 2U, "GRCAN_ACU_CONFIG_OP_PARAMS_MSG must be 2 bytes");

#define GRCAN_ACU_CELLS_PER_MSG 32U

/** Single cell voltage & temperature pair (2 bytes). */
typedef struct __attribute__((packed)) {
	/** Even byte (u8): Cell voltage | Scaled: 2.00..4.55 V | Eq: `0.01*x + 2`. */
	uint8_t voltage;
	/** Odd byte (u8): Cell temperature | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t temperature;
} GRCAN_ACU_CELL_ENTRY;
_Static_assert(sizeof(GRCAN_ACU_CELL_ENTRY) == 2U, "GRCAN_ACU_CELL_ENTRY must be 2 bytes");

/** ACU Cell Data 1 (`0x00D`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 0..31. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_1_MSG) == 64U, "GRCAN_ACU_CELL_DATA_1_MSG must be 64 bytes");

/** ACU Cell Data 2 (`0x00E`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 32..63. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_2_MSG) == 64U, "GRCAN_ACU_CELL_DATA_2_MSG must be 64 bytes");

/** ACU Cell Data 3 (`0x00F`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 64..95. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_3_MSG) == 64U, "GRCAN_ACU_CELL_DATA_3_MSG must be 64 bytes");

/** ACU Cell Data 4 (`0x010`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 96..127. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_4_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_4_MSG) == 64U, "GRCAN_ACU_CELL_DATA_4_MSG must be 64 bytes");

/** ACU Cell Data 5 (`0x011`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 128..159. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_5_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_5_MSG) == 64U, "GRCAN_ACU_CELL_DATA_5_MSG must be 64 bytes");

/* ----------------------------------------------------------------------------
 * 0x013..0x017: GR Custom Inverter Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief GR Inverter Status 1 (`GRCAN_GR_INV_STATUS_1 = 0x013`).
 * @details Bus: Primary | Route: GR Inverter -> ALL | DLC: 6 bytes | Little-Endian.
 * @note `messages.md` L530 typoed `32-43` for `u16 motor_rpm` (actual bits `32-47`).
 * @note `dc_current` is unsigned (`0..655.35 A`, cannot represent negative regen DC current).
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): AC output current | Scaled: -327.68..327.67 A | Eq: `0.01*x - 327.68`. */
	uint16_t ac_current;
	/** Bytes 2-3 (Bits 16-31, u16 LE): DC input current | Scaled: 0..655.35 A | Eq: `0.01*x`. */
	uint16_t dc_current;
	/** Bytes 4-5 (Bits 32-47, u16 LE): Output motor eRPM | Scaled: -32768..32767 RPM | Eq: `x - 32768`. */
	uint16_t motor_rpm;
} GRCAN_GR_INV_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_STATUS_1_MSG) == 6U, "GRCAN_GR_INV_STATUS_1_MSG must be 6 bytes");

/**
 * @brief GR Inverter Status 2 (`GRCAN_GR_INV_STATUS_2 = 0x014`).
 * @details Bus: Primary | Route: GR Inverter -> ALL | DLC: 6 bytes | Little-Endian.
 * @note Retains 1-byte gaps at bytes 1, 3, 5 (matching GR26 6-byte frame pending updated spec).
 *       Fixes `messages.md` L533 typo `Byte = 3` for bits `32-39` (actual Byte 4).
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): U-phase MOSFET temp | Scaled: -40..215 deg C | Eq: `x - 40`. */
	uint8_t u_temperature;
	/** Byte 1 (Bits 8-15): Reserved gap. */
	uint8_t reserved_0;
	/** Byte 2 (Bits 16-23, u8): V-phase MOSFET temp | Scaled: -40..215 deg C | Eq: `x - 40`. */
	uint8_t v_temperature;
	/** Byte 3 (Bits 24-31): Reserved gap. */
	uint8_t reserved_1;
	/** Byte 4 (Bits 32-39, u8): W-phase MOSFET temp | Scaled: -40..215 deg C | Eq: `x - 40`. */
	uint8_t w_temperature;
	/** Byte 5 (Bits 40-47): Reserved trailing gap (keeps 6-byte GR26 frame). */
	uint8_t reserved_2;
} GRCAN_GR_INV_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_STATUS_2_MSG) == 6U, "GRCAN_GR_INV_STATUS_2_MSG must be 6 bytes");

/**
 * @brief GR Inverter Status 3 (`GRCAN_GR_INV_STATUS_3 = 0x015`).
 * @details Bus: Primary | Route: GR Inverter -> ALL | DLC: 2 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Motor temp | Scaled: -40..215 deg C | Eq: `x - 40`. */
	uint8_t motor_temperature;
	/** Byte 1 (Bits 8-15): Inverter fault flags. */
	union {
		uint8_t fault_bits;
		__extension__ struct __attribute__((packed)) {
			uint8_t over_voltage_fault      : 1; /**< Bit 8 (0): TS above set max voltage. */
			uint8_t under_voltage_fault     : 1; /**< Bit 9 (1): TS below set min voltage. */
			uint8_t inverter_overtemp_fault : 1; /**< Bit 10 (2): Inverter over max temp. */
			uint8_t motor_overtemp_fault    : 1; /**< Bit 11 (3): Motor over max temp. */
			uint8_t transistor_fault        : 1; /**< Bit 12 (4): MOSFET / gate-driver error. */
			uint8_t encoder_fault           : 1; /**< Bit 13 (5): Encoder comm/calc error. */
			uint8_t can_fault               : 1; /**< Bit 14 (6): CAN error or timeout. */
			uint8_t fault_reserved          : 1; /**< Bit 15 (7): Reserved (0). */
		};
	};
} GRCAN_GR_INV_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_STATUS_3_MSG) == 2U, "GRCAN_GR_INV_STATUS_3_MSG must be 2 bytes");

/**
 * @brief GR Inverter Config (`GRCAN_GR_INV_CONFIG = 0x016`).
 * @details Bus: Primary | Route: ECU -> GR Inverter | DLC: 7 bytes | Little-Endian.
 * @warning SPEC LENGTH AMBIGUITY: `messages.md` L546-547 lists Byte `6` / `^` (=6) with
 *          bits `49-63` UNUSED (spanning 8B). Sized to 7 bytes matching Byte column `6`,
 *          GR25 CSV (`7`), and GR26 DBC (`7`); note GR26's unpacked C struct padded to 8B.
 *          Also confirm `"0 is no limit"` vs offset equation `x - 32768`.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Max AC output current | Scaled: -327.68..327.67 A | Eq: `0.01*x - 327.68`. */
	uint16_t max_ac_current;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Max DC current | Scaled: -327.68..327.67 A | Eq: `0.01*x - 327.68`. */
	uint16_t max_dc_current;
	/** Bytes 4-5 (Bits 32-47, u16 LE): Absolute max RPM limit | Scaled: -32768..32767 RPM | Eq: `x - 32768`. */
	uint16_t absolute_max_rpm_limit;
	/** Byte 6 (Bits 48-55): Motor direction flag. */
	union {
		uint8_t motor_direction_byte;
		__extension__ struct __attribute__((packed)) {
			uint8_t motor_direction : 1; /**< Bit 48 (0): 1 = motor direction inverted. */
			uint8_t dir_reserved    : 7; /**< Bits 49-55 (1-7): Reserved (0). */
		};
	};
} GRCAN_GR_INV_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_CONFIG_MSG) == 7U, "GRCAN_GR_INV_CONFIG_MSG must be 7 bytes");

/**
 * @brief GR Inverter Command (`GRCAN_GR_INV_CMD = 0x017`).
 * @details Bus: Primary | Route: ECU -> GR Inverter | DLC: 8 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Commanded AC current | Scaled: -327.68..327.67 A | Eq: `0.01*x - 327.68`. */
	uint16_t set_ac_current;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Commanded DC current | Scaled: -327.68..327.67 A | Eq: `0.01*x - 327.68`. */
	uint16_t set_dc_current;
	/** Bytes 4-5 (Bits 32-47, u16 LE): RPM limit | Scaled: -32768..32767 RPM | Eq: `x - 32768`. */
	uint16_t rpm_limit;
	/** Byte 6 (Bits 48-55, u8): Field weakening strength | Scaled: 0..25.5 A | Eq: `0.1*x`. */
	uint8_t field_weakening;
	/** Byte 7 (Bits 56-63): Drive enable flag. */
	union {
		uint8_t enable_byte;
		__extension__ struct __attribute__((packed)) {
			uint8_t enable          : 1; /**< Bit 56 (0): Write 1 every 100 ms to enable inverter. */
			uint8_t enable_reserved : 7; /**< Bits 57-63 (1-7): Reserved (0). */
		};
	};
} GRCAN_GR_INV_CMD_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_CMD_MSG) == 8U, "GRCAN_GR_INV_CMD_MSG must be 8 bytes");

/* ----------------------------------------------------------------------------
 * 0x01A, 0x01B, 0x022: Driver Interface Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief Dashpanel Status (`GRCAN_DASHPANEL_STATUS = 0x01A`).
 * @details Bus: Primary | Route: Dash Panel -> ECU | DLC: 4 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7): Button presses, fault lamps, and TC switch. */
	union {
		uint8_t flags_0;
		__extension__ struct __attribute__((packed)) {
			uint8_t ts_active_pressed     : 1; /**< Bit 0: TS Active button short press. */
			uint8_t ts_active_long_press  : 1; /**< Bit 1: TS Active button long press. */
			uint8_t rtd_pressed           : 1; /**< Bit 2: RTD button short press. */
			uint8_t rtd_long_press        : 1; /**< Bit 3: RTD button long press. */
			uint8_t bms_light_on          : 1; /**< Bit 4: BMS light illuminated. */
			uint8_t imd_light_on          : 1; /**< Bit 5: IMD light illuminated. */
			uint8_t bspd_light_on         : 1; /**< Bit 6: BSPD light illuminated. */
			uint8_t traction_ctrl_engaged : 1; /**< Bit 7: Traction control switch engaged. */
		};
	};
	/** Byte 1 (Bits 8-15): Light bar rumble and brake light status. */
	union {
		uint8_t flags_1;
		__extension__ struct __attribute__((packed)) {
			uint8_t rumble_active   : 1; /**< Bit 8 (0): Light bar rumble effect active. */
			uint8_t brake_light_on  : 1; /**< Bit 9 (1): Brake light currently illuminated. */
			uint8_t flags_1_reserved: 6; /**< Bits 10-15 (2-7): Reserved (0). */
		};
	};
	/** Byte 2 (Bits 16-23, u8): Light bar green fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_green;
	/** Byte 3 (Bits 24-31, u8): Light bar red fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_red;
} GRCAN_DASHPANEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_STATUS_MSG) == 4U, "GRCAN_DASHPANEL_STATUS_MSG must be 4 bytes");

/**
 * @brief Dashpanel Command (`GRCAN_DASHPANEL_CMD = 0x01B`).
 * @details Bus: Primary | Route: ECU -> Dash Panel | DLC: 3 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7): Fault/brake light and light bar rumble commands. */
	union {
		uint8_t flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t bms_light_on   : 1; /**< Bit 0: Command BMS light on/off. */
			uint8_t imd_light_on   : 1; /**< Bit 1: Command IMD light on/off. */
			uint8_t bspd_light_on  : 1; /**< Bit 2: Command BSPD light on/off. */
			uint8_t brake_light_on : 1; /**< Bit 3: Command brake light indicator on/off. */
			uint8_t rumble_active  : 1; /**< Bit 4: Command light bar rumble active. */
			uint8_t flags_reserved : 3; /**< Bits 5-7: Reserved (0). */
		};
	};
	/** Byte 1 (Bits 8-15, u8): Light bar green fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_green;
	/** Byte 2 (Bits 16-23, u8): Light bar red fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_red;
} GRCAN_DASHPANEL_CMD_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_CMD_MSG) == 3U, "GRCAN_DASHPANEL_CMD_MSG must be 3 bytes");

/**
 * @brief Steering Wheel Status (`GRCAN_STEERING_WHEEL_STATUS = 0x022`).
 * @details Bus: Primary | Route: Steering Wheel -> ECU | DLC: 2 bytes | Little-Endian.
 * @note `messages.md` L449-450 carried `Byte = ^` (0) while `Bit Start = 8-11, 12-15`
 *       places both dials in Byte 1 (2 bytes total).
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7): Paddle & launch control button states. */
	union {
		uint8_t buttons;
		__extension__ struct __attribute__((packed)) {
			uint8_t left_regen_paddle_held  : 1; /**< Bit 0: Left regen paddle held (non-latching). */
			uint8_t right_regen_paddle_held : 1; /**< Bit 1: Right regen paddle held (non-latching). */
			uint8_t launch_control_engaged  : 1; /**< Bit 2: Launch control button held. */
			uint8_t buttons_reserved        : 5; /**< Bits 3-7: Reserved (0). */
		};
	};
	/** Byte 1 (Bits 8-15): Left & right 12-position rotary dial settings (0..11). */
	union {
		uint8_t dials;
		__extension__ struct __attribute__((packed)) {
			uint8_t left_dial_setting  : 4; /**< Bits 8-11 (u4): Left dial setting (0..11). */
			uint8_t right_dial_setting : 4; /**< Bits 12-15 (u4): Right dial setting (0..11). */
		};
	};
} GRCAN_STEERING_WHEEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_STEERING_WHEEL_STATUS_MSG) == 2U, "GRCAN_STEERING_WHEEL_STATUS_MSG must be 2 bytes");

/* ----------------------------------------------------------------------------
 * 0x02E..0x02F: ECU Data Bus Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief ECU Data (`GRCAN_ECU_DATA = 0x02E`).
 * @details Bus: Data (CAN FD) | Route: ECU -> ALL | DLC: 8 bytes | Little-Endian.
 * @note Fixes `messages.md` L50-51 overlap (`48-59` + `59-63` -> reserved is `60-63`).
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Front brake pressure | Scaled: 0..2621.4 PSI | Eq: `0.04*x`. */
	uint16_t brake_f;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Rear brake pressure | Scaled: 0..2621.4 PSI | Eq: `0.04*x`. */
	uint16_t brake_r;
	/** Byte 4 (Bits 32-39, u8): APPS 1 travel | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t apps_1_percentage;
	/** Byte 5 (Bits 40-47, u8): APPS 2 travel | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t apps_2_percentage;
	/** Bytes 6-7 (Bits 48-63, u16 LE): 12-bit steering angle raw ADC + 4 reserved bits. */
	union {
		uint16_t steering_angle_raw;
		__extension__ struct __attribute__((packed)) {
			uint16_t steering_angle          : 12; /**< Bits 48-59 (u12): Raw steering ADC counts (0..4095). */
			uint16_t steering_angle_reserved : 4;  /**< Bits 60-63: Reserved (0). */
		};
	};
} GRCAN_ECU_DATA_MSG;
_Static_assert(sizeof(GRCAN_ECU_DATA_MSG) == 8U, "GRCAN_ECU_DATA_MSG must be 8 bytes");

/**
 * @brief ECU Config (`GRCAN_ECU_CONFIG = 0x02F`).
 * @details Bus: Data (CAN FD) | Route: ECU -> ALL | DLC: 8 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (u8): Brake BSE minimum for mechanical braking | Scaled: 0..2000 PSI | Eq: `400*x/51`. */
	uint8_t brake_bse_min;
	/** Byte 1 (u8): BMS ongoing-failure max threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t bms_min_threshold;
	/** Byte 2 (u8): BMS latched-failure min threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t bms_max_threshold;
	/** Byte 3 (u8): IMD ongoing-failure max threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t imd_min_threshold;
	/** Byte 4 (u8): IMD latched-failure min threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t imd_max_threshold;
	/** Byte 5 (u8): BSPD ongoing-failure max threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t bspd_min_threshold;
	/** Byte 6 (u8): BSPD latched-failure min threshold | Scaled: 0..3.3 V | Eq: `11*x/850`. */
	uint8_t bspd_max_threshold;
	/** Byte 7 (u8): Maximum precharge time | Scaled: 0..25.5 s | Eq: `x/10`. */
	uint8_t max_precharge_time;
} GRCAN_ECU_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_ECU_CONFIG_MSG) == 8U, "GRCAN_ECU_CONFIG_MSG must be 8 bytes");

/* ----------------------------------------------------------------------------
 * 0x051..0x052: Legacy-Mapped Sensor Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief Suspension Data (`GRCAN_SUSPENSION_DATA = 0x051`).
 * @details Bus: Data (CAN FD) | Route: Suspension 0/1 -> DEBUG | DLC: 6 bytes (4x u12 LE).
 */
typedef union {
	uint8_t raw[6]; /**< Raw 6-byte wire payload. */
	__extension__ struct __attribute__((packed)) {
		uint16_t heave_distance     : 12; /**< Bits 0-11  (u12): Heave linpot (0=disc) | 0..1.82 in | Eq: `x/2250`. */
		uint16_t roll_distance      : 12; /**< Bits 12-23 (u12): Roll linpot (0=disc)  | 0..1.82 in | Eq: `x/2250`. */
		uint16_t left_pushrod_load  : 12; /**< Bits 24-35 (u12): Left pushrod (0=disc) | 0..12      | Eq: `4*x/1365`. */
		uint16_t right_pushrod_load : 12; /**< Bits 36-47 (u12): Right pushrod (0=disc)| 0..12      | Eq: `4*x/1365`. */
	};
} GRCAN_SUSPENSION_DATA_MSG;
_Static_assert(sizeof(GRCAN_SUSPENSION_DATA_MSG) == 6U, "GRCAN_SUSPENSION_DATA_MSG must be 6 bytes");

/**
 * @brief Inboard Data (`GRCAN_INBOARD_DATA = 0x052`).
 * @details Bus: Data (CAN FD) | Route: Inboard 0/1/2/3 -> DEBUG | DLC: 5 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Measured ToF target distance (mm, 0..65535). */
	uint16_t distance;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Distance noise sigma estimator (mm, 0..65535). */
	uint16_t sigma;
	/** Byte 4 (Bits 32-39, u8 map): Target validity status code (see ST UM3177 Section 4.3 Table 7). */
	uint8_t validity_mapping;
} GRCAN_INBOARD_DATA_MSG;
_Static_assert(sizeof(GRCAN_INBOARD_DATA_MSG) == 5U, "GRCAN_INBOARD_DATA_MSG must be 5 bytes");

/* ----------------------------------------------------------------------------
 * 0x060..0x06A: New GR27 Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief Accelerator Pedal Position (`GRCAN_ACCELERATOR_PEDAL_POSITION = 0x060`).
 * @details Bus: Primary | Route: PSC -> ECU | DLC: 3 bytes | Little-Endian.
 * @note Byte 2 fault flags shifted back by 1 bit per authoritative resolution so bit 0
 *       is filled (`apps_1_disconnected` = bit 0, `apps_2_disconnected` = bit 1,
 *       `apps_signals_differ` = bit 2, bits 3-7 reserved).
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): APPS 1 pedal travel | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t apps_1_percentage;
	/** Byte 1 (Bits 8-15, u8): APPS 2 pedal travel | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t apps_2_percentage;
	/** Byte 2 (Bits 16-23): APPS plausibility & disconnect fault flags. */
	union {
		uint8_t fault_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t apps_1_disconnected : 1; /**< Bit 16 (0): APPS 1 disconnected implausibility. */
			uint8_t apps_2_disconnected : 1; /**< Bit 17 (1): APPS 2 disconnected implausibility. */
			uint8_t apps_signals_differ : 1; /**< Bit 18 (2): >10% travel & >10% APPS disagreement. */
			uint8_t fault_reserved      : 5; /**< Bits 19-23 (3-7): Reserved (0). */
		};
	};
} GRCAN_ACCELERATOR_PEDAL_POSITION_MSG;
_Static_assert(sizeof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG) == 3U, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG must be 3 bytes");

/**
 * @brief Outboard Data (`GRCAN_OUTBOARD_DATA = 0x061`).
 * @details Bus: Data (CAN FD, 16B DLC) | Route: Outboard 0/1/2/3 -> ECU | DLC: 16 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (i16 LE): X acceleration (car frame) | Scaled: -32.768..32.767 g | Eq: `x/1000`. */
	int16_t accel_x;
	/** Bytes 2-3 (i16 LE): Y acceleration (car frame) | Scaled: -32.768..32.767 g | Eq: `x/1000`. */
	int16_t accel_y;
	/** Bytes 4-5 (i16 LE): Z acceleration (car frame) | Scaled: -32.768..32.767 g | Eq: `x/1000`. */
	int16_t accel_z;
	/** Bytes 6-7 (i16 LE): X roll rate | Scaled: -327.68..327.67 deg/s | Eq: `x/100`. */
	int16_t gyro_x;
	/** Bytes 8-9 (i16 LE): Y pitch rate | Scaled: -327.68..327.67 deg/s | Eq: `x/100`. */
	int16_t gyro_y;
	/** Bytes 10-11 (i16 LE): Z yaw rate | Scaled: -327.68..327.67 deg/s | Eq: `x/100`. */
	int16_t gyro_z;
	/** Bytes 12-13 (u16 LE): Absolute calculated wheel speed | Scaled: 0..3276.75 RPM | Eq: `0.05*x`. */
	uint16_t wheel_speed;
	/** Byte 14 (Bits 112-119): IMU saturation & BMI fault flags. */
	union {
		uint8_t status_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t accel_x_saturated : 1; /**< Bit 112 (0): X acceleration saturated. */
			uint8_t accel_y_saturated : 1; /**< Bit 113 (1): Y acceleration saturated. */
			uint8_t accel_z_saturated : 1; /**< Bit 114 (2): Z acceleration saturated. */
			uint8_t gyro_x_saturated  : 1; /**< Bit 115 (3): X gyroscope saturated. */
			uint8_t gyro_y_saturated  : 1; /**< Bit 116 (4): Y gyroscope saturated. */
			uint8_t gyro_z_saturated  : 1; /**< Bit 117 (5): Z gyroscope saturated. */
			uint8_t bmi_config_error  : 1; /**< Bit 118 (6): BMI IMU rejected configuration. */
			uint8_t bmi_fatal_error   : 1; /**< Bit 119 (7): BMI IMU fatal internal error. */
		};
	};
	/** Byte 15 (Bits 120-127): Reserved padding (aligns to 16-byte CAN FD DLC). */
	uint8_t reserved;
} GRCAN_OUTBOARD_DATA_MSG;
_Static_assert(sizeof(GRCAN_OUTBOARD_DATA_MSG) == 16U, "GRCAN_OUTBOARD_DATA_MSG must be 16 bytes");

/**
 * @brief GLVPD Command (`GRCAN_GLVPD_CMD = 0x062`).
 * @details Bus: Primary | Route: ECU -> ALL (GLVPD 1/2/3) | DLC: 2 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	union {
		uint16_t efuse_enable_mask;
		__extension__ struct __attribute__((packed)) {
			uint16_t enable_efuse_1  : 1; /**< Bit 0:  Enable eFuse 1 (MCU 1). */
			uint16_t enable_efuse_2  : 1; /**< Bit 1:  Enable eFuse 2 (MCU 1). */
			uint16_t enable_efuse_3  : 1; /**< Bit 2:  Enable eFuse 3 (MCU 1). */
			uint16_t enable_efuse_4  : 1; /**< Bit 3:  Enable eFuse 4 (MCU 1). */
			uint16_t enable_efuse_5  : 1; /**< Bit 4:  Enable eFuse 5 (MCU 2). */
			uint16_t enable_efuse_6  : 1; /**< Bit 5:  Enable eFuse 6 (MCU 2). */
			uint16_t enable_efuse_7  : 1; /**< Bit 6:  Enable eFuse 7 (MCU 2). */
			uint16_t enable_efuse_8  : 1; /**< Bit 7:  Enable eFuse 8 (MCU 2). */
			uint16_t enable_efuse_9  : 1; /**< Bit 8:  Enable eFuse 9 (MCU 3). */
			uint16_t enable_efuse_10 : 1; /**< Bit 9:  Enable eFuse 10 (MCU 3). */
			uint16_t enable_efuse_11 : 1; /**< Bit 10: Enable eFuse 11 (MCU 3). */
			uint16_t enable_efuse_12 : 1; /**< Bit 11: Enable eFuse 12 (MCU 3). */
			uint16_t efuse_reserved  : 4; /**< Bits 12-15: Reserved (0). */
		};
	};
} GRCAN_GLVPD_CMD_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_CMD_MSG) == 2U, "GRCAN_GLVPD_CMD_MSG must be 2 bytes");

/**
 * @brief GLVPD Input Status (`GRCAN_GLVPD_INPUT_STATUS = 0x063`).
 * @details Bus: Primary | Route: GLVPD 2 -> ECU | DLC: 3 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, i16 LE): GLV battery input current on MCU 2 | Scaled: -32.768..32.767 A | Eq: `0.001*x`. */
	int16_t input_current;
	/** Byte 2 (Bits 16-23, u8): GLV battery input voltage on MCU 2 | Scaled: 12.00..28.32 V | Eq: `0.064*x + 12`. */
	uint8_t input_voltage;
} GRCAN_GLVPD_INPUT_STATUS_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_INPUT_STATUS_MSG) == 3U, "GRCAN_GLVPD_INPUT_STATUS_MSG must be 3 bytes");

/**
 * @brief RTD Speaker Command (`GRCAN_RTD_SPEAKER_CMD = 0x064`).
 * @details Bus: Primary | Route: ECU -> RTD Speaker | DLC: 2 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): SD card audio file index to play (0..255). */
	uint8_t file_index;
	/** Byte 1 (Bits 8-15): Duration and debug volume mode. */
	union {
		uint8_t control;
		__extension__ struct __attribute__((packed)) {
			uint8_t duration : 7; /**< Bits 8-14 (u7): Play duration (0=to end) | Scaled: 0..12.7 s | Eq: `0.1*x`. */
			uint8_t debug    : 1; /**< Bit 15 (7): 0 = max volume, 1 = quieter debug volume. */
		};
	};
} GRCAN_RTD_SPEAKER_CMD_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_CMD_MSG) == 2U, "GRCAN_RTD_SPEAKER_CMD_MSG must be 2 bytes");

/**
 * @brief RTD Speaker Status (`GRCAN_RTD_SPEAKER_STATUS = 0x065`).
 * @details Bus: Primary | Route: RTD Speaker -> ECU | DLC: 2 bytes | Little-Endian.
 * @note `messages.md` L61 lists `0.1*x - 0.1` with Scaled Max `12.7` (actual max `12.6 s` at x=127);
 *       confirm whether `0.1*x` (matching Command) was intended.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Currently playing audio file index (0 = not playing). */
	uint8_t file_index;
	/** Byte 1 (Bits 8-15): Duration and file-not-found flag. */
	union {
		uint8_t status;
		__extension__ struct __attribute__((packed)) {
			uint8_t duration  : 7; /**< Bits 8-14 (u7): Audio duration (0=longer) | Raw: 0..127 | Spec Eq: `0.1*x - 0.1`. */
			uint8_t not_found : 1; /**< Bit 15 (7): Last requested audio file not found. */
		};
	};
} GRCAN_RTD_SPEAKER_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_STATUS_MSG) == 2U, "GRCAN_RTD_SPEAKER_STATUS_MSG must be 2 bytes");

/** Single 16-bit eFuse rail telemetry entry for GLVPD Rail Status 1..3. */
typedef union {
	uint16_t raw;
	__extension__ struct __attribute__((packed)) {
		uint16_t current_draw : 12; /**< Bits 0-11 (u12): eFuse current | Scaled: 0..12.285 A | Eq: `0.003*x`. */
		uint16_t supply_good  : 1;  /**< Bit 12: Supply good on eFuse. */
		uint16_t fault        : 1;  /**< Bit 13: Fault active on eFuse. */
		uint16_t enabled      : 1;  /**< Bit 14: eFuse currently enabled. */
		uint16_t reserved     : 1;  /**< Bit 15: Reserved (0). */
	};
} GRCAN_GLVPD_RAIL_ENTRY;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_ENTRY) == 2U, "GRCAN_GLVPD_RAIL_ENTRY must be 2 bytes");

/** GLVPD Rail Status 1 (`0x066`, GLVPD 1 -> DEBUG, Primary, 8 bytes): eFuses 1..4 on MCU 1. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_1_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_1_MSG must be 8 bytes");

/** GLVPD Rail Status 2 (`0x067`, GLVPD 2 -> DEBUG, Primary, 8 bytes): eFuses 5..8 on MCU 2. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_2_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_2_MSG must be 8 bytes");

/** GLVPD Rail Status 3 (`0x068`, GLVPD 3 -> DEBUG, Primary, 8 bytes): eFuses 9..12 on MCU 3. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_3_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_3_MSG must be 8 bytes");

/**
 * @brief Radio Command (`GRCAN_RADIO_CMD = 0x069`).
 * @details Bus: Primary | Route: **Steering Wheel -> Radio** | DLC: 1 byte | Little-Endian.
 */
typedef union {
	uint8_t raw;
	__extension__ struct __attribute__((packed)) {
		uint8_t transmit   : 1; /**< Bit 0: 0 = not transmitting, 1 = transmit / PTT active. */
		uint8_t timeout_cs : 7; /**< Bits 1-7 (u7): Active TX timeout in centiseconds (0 = default, 1..127 = 0.01..1.27 s, Eq: `0.01*x` s). */
	};
} GRCAN_RADIO_CMD_MSG;
_Static_assert(sizeof(GRCAN_RADIO_CMD_MSG) == 1U, "GRCAN_RADIO_CMD_MSG must be 1 byte");

/**
 * @brief Radio Status (`GRCAN_RADIO_STATUS = 0x06A`).
 * @details Bus: Primary | Route: **Radio -> Steering Wheel** | DLC: 1 byte | Little-Endian.
 *          Matches `initcanspec27/messages.md` L451-452 (`Message PTT` + `Time on`).
 */
typedef union {
	uint8_t raw;
	__extension__ struct __attribute__((packed)) {
		uint8_t message_ptt : 1; /**< Bit 0: Radio on/transmitting (bool, 0 = off, 1 = on). */
		uint8_t time_on     : 7; /**< Bits 1-7 (u7): How long radio has been on | Scaled: 0..381 s | Eq: `3*x` s. */
	};
} GRCAN_RADIO_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RADIO_STATUS_MSG) == 1U, "GRCAN_RADIO_STATUS_MSG must be 1 byte");

/* ============================================================================
 * SECTION 2: VERIFIED THIRD-PARTY VENDOR CAN PAYLOADS
 * ============================================================================ */

/* ----------------------------------------------------------------------------
 * 2.1 DTI HV-500 Inverter — CAN2 Map V2.3 (Node ID 0x16, Primary Bus)
 *     29-bit Extended | **BIG-ENDIAN (Motorola)**
 *     Multi-byte fields use explicit `_be[]` byte arrays to prevent endian bugs.
 * ---------------------------------------------------------------------------- */

/** DTI V2.3 Data 1 (`DTI_DATA_1_CAN_ID = 0x00000016`, 8B BE): Motion & DC voltage. */
typedef struct __attribute__((packed)) {
	uint8_t erpm_be[4];          /**< Bytes 0-3 (i32 BE): Electrical RPM (`Motor RPM * pole_pairs`). */
	uint8_t duty_cycle_be[2];    /**< Bytes 4-5 (i16 BE): Duty cycle | Scale: `0.1*x` %. */
	uint8_t input_voltage_be[2]; /**< Bytes 6-7 (i16 BE): DC link voltage | Scale: `1*x` V. */
} DTI_DATA_1_MSG;
_Static_assert(sizeof(DTI_DATA_1_MSG) == 8U, "DTI_DATA_1_MSG must be 8 bytes");

/** DTI V2.3 Data 2 (`DTI_DATA_2_CAN_ID = 0x00000116`, 8B BE): AC & DC currents. */
typedef struct __attribute__((packed)) {
	uint8_t ac_current_be[2]; /**< Bytes 0-1 (i16 BE): Motor AC current | Scale: `0.1*x` Apk. */
	uint8_t dc_current_be[2]; /**< Bytes 2-3 (i16 BE): DC bus current | Scale: `0.1*x` Adc. */
	uint8_t reserved[4];      /**< Bytes 4-7: Unused (`0xFF`). */
} DTI_DATA_2_MSG;
_Static_assert(sizeof(DTI_DATA_2_MSG) == 8U, "DTI_DATA_2_MSG must be 8 bytes");

/** DTI V2.3 Data 3 (`DTI_DATA_3_CAN_ID = 0x00000216`, 8B BE): Temperatures & fault code. */
typedef struct __attribute__((packed)) {
	uint8_t controller_temp_be[2]; /**< Bytes 0-1 (i16 BE): Inverter temp | Scale: `0.1*x` deg C. */
	uint8_t motor_temp_be[2];      /**< Bytes 2-3 (i16 BE): Motor temp | Scale: `0.1*x` deg C. */
	uint8_t fault_code;            /**< Byte 4 (u8): Active fault (`0` = none, `1..14` per DTI V2.3). */
	uint8_t reserved[3];           /**< Bytes 5-7: Unused (`0xFF`). */
} DTI_DATA_3_MSG;
_Static_assert(sizeof(DTI_DATA_3_MSG) == 8U, "DTI_DATA_3_MSG must be 8 bytes");

/** DTI V2.3 Data 4 (`DTI_DATA_4_CAN_ID = 0x00000316`, 8B BE): FOC Id & Iq. */
typedef struct __attribute__((packed)) {
	uint8_t foc_id_be[4]; /**< Bytes 0-3 (i32 BE): FOC Id | Scale: `0.01*x` Apk. */
	uint8_t foc_iq_be[4]; /**< Bytes 4-7 (i32 BE): FOC Iq | Scale: `0.01*x` Apk. */
} DTI_DATA_4_MSG;
_Static_assert(sizeof(DTI_DATA_4_MSG) == 8U, "DTI_DATA_4_MSG must be 8 bytes");

/** DTI V2.3 Data 5 (`DTI_DATA_5_CAN_ID = 0x00000416`, 8B): Inputs, drive enable, limits, map version. */
typedef struct __attribute__((packed)) {
	int8_t throttle_pct; /**< Byte 0 (i8): Throttle signal (%). */
	int8_t brake_pct;    /**< Byte 1 (i8): Brake signal (%). */
	/** Byte 2: Digital inputs 1-4 (bits 0-3) and digital outputs 1-4 (bits 4-7). */
	union {
		uint8_t digital_io;
		__extension__ struct __attribute__((packed)) {
			uint8_t digital_in_1  : 1;
			uint8_t digital_in_2  : 1;
			uint8_t digital_in_3  : 1;
			uint8_t digital_in_4  : 1;
			uint8_t digital_out_1 : 1;
			uint8_t digital_out_2 : 1;
			uint8_t digital_out_3 : 1;
			uint8_t digital_out_4 : 1;
		};
	};
	uint8_t drive_enable; /**< Byte 3 (u8): `1` = drive enabled, `0` = disabled. */
	/** Byte 4: Active limiter flags high byte (per DTI V2.3 byte 4). */
	union {
		uint8_t limit_flags_hi;
		__extension__ struct __attribute__((packed)) {
			uint8_t copper_plate_temp_limit : 1; /**< Bit 0 (0x0100): Copper plate / cap temp limit. */
			uint8_t dc_current_limit        : 1; /**< Bit 1 (0x0200): DC current limit active. */
			uint8_t drive_not_enabled_limit : 1; /**< Bit 2 (0x0400): Drive not enabled. */
			uint8_t limit_hi_reserved_3     : 1; /**< Bit 3 (0x0800): Reserved / IGBT accel temp. */
			uint8_t inverter_temp_limit     : 1; /**< Bit 4 (0x1000): Inverter temp limit active. */
			uint8_t battery_voltage_limit   : 1; /**< Bit 5 (0x2000): Battery undervoltage limit active. */
			uint8_t limit_hi_reserved_6     : 1; /**< Bit 6 (0x4000): Reserved / motor accel temp. */
			uint8_t motor_temp_limit        : 1; /**< Bit 7 (0x8000): Motor temp limit active. */
		};
	};
	/** Byte 5: Active limiter flags low byte (per DTI V2.3 byte 5). */
	union {
		uint8_t limit_flags_lo;
		__extension__ struct __attribute__((packed)) {
			uint8_t rpm_reverse_limit : 1; /**< Bit 0 (0x0001): Reverse ERPM limit active. */
			uint8_t rpm_forward_limit : 1; /**< Bit 1 (0x0002): Forward ERPM limit active. */
			uint8_t power_limit       : 1; /**< Bit 2 (0x0004): Configured power limit active. */
			uint8_t limit_lo_reserved : 5; /**< Bits 3-7: Reserved (0). */
		};
	};
	uint8_t reserved;        /**< Byte 6: Unused (`0xFF`). */
	uint8_t can_map_version; /**< Byte 7 (u8): Active CAN2 map version (`23` = V2.3). */
} DTI_DATA_5_MSG;
_Static_assert(sizeof(DTI_DATA_5_MSG) == 8U, "DTI_DATA_5_MSG must be 8 bytes");

/* ----------------------------------------------------------------------------
 * 2.2 2026 FSAE EV Standard Energy Meter (Charging Bus, 11-bit Std ID, LE)
 * ---------------------------------------------------------------------------- */

_Static_assert(sizeof(float) == 4U, "IEEE-754 float must be 4 bytes for FSAE EM");

/** FSAE EM Measurement (`EM_MEAS_CAN_ID = 0x10D`, 11-bit Std, 8B LE). */
typedef struct __attribute__((packed)) {
	float current_a; /**< Bytes 0-3 (float LE): Tractive system current (A). */
	float voltage_v; /**< Bytes 4-7 (float LE): Tractive system voltage (V). */
} EM_MEAS_MSG;
_Static_assert(sizeof(EM_MEAS_MSG) == 8U, "EM_MEAS_MSG must be 8 bytes");

/** FSAE EM Team Data 1 (`EM_TEAM_DATA_1_CAN_ID = 0x30D`, 11-bit Std, 8B LE, Optional). */
typedef struct __attribute__((packed)) {
	int32_t team_signal_1;
	int32_t team_signal_2;
} EM_TEAM_DATA_1_MSG;
_Static_assert(sizeof(EM_TEAM_DATA_1_MSG) == 8U, "EM_TEAM_DATA_1_MSG must be 8 bytes");

/** FSAE EM Team Data 2 (`EM_TEAM_DATA_2_CAN_ID = 0x30E`, 11-bit Std, 8B LE, Optional). */
typedef struct __attribute__((packed)) {
	int32_t team_signal_3;
	int32_t team_signal_4;
} EM_TEAM_DATA_2_MSG;
_Static_assert(sizeof(EM_TEAM_DATA_2_MSG) == 8U, "EM_TEAM_DATA_2_MSG must be 8 bytes");

/** FSAE EM Status (`EM_STATUS_CAN_ID = 0x40D`, 11-bit Std, 8B LE). */
typedef struct __attribute__((packed)) {
	union {
		uint8_t status_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t violation         : 1; /**< Bit 0: Rule violation occurred. */
			uint8_t logging           : 1; /**< Bit 1: EM actively logging. */
			uint8_t fault_active      : 1; /**< Bit 2: Fault currently active. */
			uint8_t fault_prev_active : 1; /**< Bit 3: Fault previously active. */
			uint8_t status_reserved   : 4; /**< Bits 4-7: Reserved. */
		};
	};
	float energy_whr;    /**< Bytes 1-4 (float LE): Accumulated energy (Whr). */
	uint8_t reserved[3]; /**< Bytes 5-7: Unused. */
} EM_STATUS_MSG;
_Static_assert(sizeof(EM_STATUS_MSG) == 8U, "EM_STATUS_MSG must be 8 bytes");

/** FSAE EM Temperature (`EM_TEMP_CAN_ID = 0x60D`, 11-bit Std, ACU -> EM REQUIRED >= 4 Hz, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t max_cell_temp; /**< Bytes 0-1 (u16 LE): Max cell temp | Eq: `0.1*x` deg C. */
	uint16_t min_cell_temp; /**< Bytes 2-3 (u16 LE): Min cell temp | Eq: `0.1*x` deg C. */
	uint16_t avg_cell_temp; /**< Bytes 4-5 (u16 LE): Avg cell temp | Eq: `0.1*x` deg C. */
	uint8_t reserved[2];    /**< Bytes 6-7: Unused (`0x00`). */
} EM_TEMP_MSG;
_Static_assert(sizeof(EM_TEMP_MSG) == 8U, "EM_TEMP_MSG must be 8 bytes");

/* ----------------------------------------------------------------------------
 * 2.3 Elcon / TC Charger HK-LF-540-14 (Charging Bus, 29-bit J1939, BIG-ENDIAN)
 * ---------------------------------------------------------------------------- */

/** Elcon Charger Control (`CHARGER_CONTROL_CAN_ID = 0x1806E5F4`, 8B BE). */
typedef struct __attribute__((packed)) {
	uint8_t max_voltage_hi; /**< Byte 0: Max voltage MSB (`0.1 V/bit`). */
	uint8_t max_voltage_lo; /**< Byte 1: Max voltage LSB (`0.1 V/bit`). */
	uint8_t max_current_hi; /**< Byte 2: Max current MSB (`0.1 A/bit`). */
	uint8_t max_current_lo; /**< Byte 3: Max current LSB (`0.1 A/bit`). */
	uint8_t control;        /**< Byte 4: `0` = Start charging, `1` = Stop charging. */
	uint8_t reserved[3];    /**< Bytes 5-7: Reserved (`0x00`). */
} CHARGER_CONTROL_MSG;
_Static_assert(sizeof(CHARGER_CONTROL_MSG) == 8U, "CHARGER_CONTROL_MSG must be 8 bytes");

/** Elcon Charger Status/Data (`CHARGER_DATA_CAN_ID = 0x18FF50E5`, 8B BE). */
typedef struct __attribute__((packed)) {
	uint8_t output_voltage_hi; /**< Byte 0: Output voltage MSB (`0.1 V/bit`). */
	uint8_t output_voltage_lo; /**< Byte 1: Output voltage LSB (`0.1 V/bit`). */
	uint8_t output_current_hi; /**< Byte 2: Output current MSB (`0.1 A/bit`). */
	uint8_t output_current_lo; /**< Byte 3: Output current LSB (`0.1 A/bit`). */
	union {
		uint8_t status_flags;
		__extension__ struct __attribute__((packed)) {
			uint8_t hardware_failure     : 1; /**< Bit 0: Hardware failure. */
			uint8_t over_temp            : 1; /**< Bit 1: Over-temperature protection. */
			uint8_t input_voltage_error  : 1; /**< Bit 2: Input voltage error. */
			uint8_t starting_state_error : 1; /**< Bit 3: Off / reverse polarity / NC. */
			uint8_t comm_timeout         : 1; /**< Bit 4: Communication timeout. */
			uint8_t status_reserved      : 3; /**< Bits 5-7: Reserved. */
		};
	};
	uint8_t reserved[3]; /**< Bytes 5-7: Reserved. */
} CHARGER_DATA_MSG;
_Static_assert(sizeof(CHARGER_DATA_MSG) == 8U, "CHARGER_DATA_MSG must be 8 bytes");

/* ----------------------------------------------------------------------------
 * 2.4 Bender ISOMETER iso175 IMD (Charging Bus, 29-bit J1939, LITTLE-ENDIAN)
 * ---------------------------------------------------------------------------- */

/** Bender iso175 PGN_Info_General (`IMD_GENERAL_CAN_ID = 0x18FF01F4`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t r_iso_corrected; /**< Bytes 0-1 (u16 LE): Isolation resistance (kOhm; 65535=SNV). */
	uint8_t r_iso_status;     /**< Byte 2: `0xFC`/`0xFD` startup, `0xFE` normal, `0xFF` SNV. */
	uint8_t iso_meas_count;   /**< Byte 3: Measurement counter (0..255). */
	union {
		uint16_t status_warnings_alarms;
		__extension__ struct __attribute__((packed)) {
			uint16_t device_error_active : 1; /**< Bit 0: Device error active. */
			uint16_t hv_pos_conn_failure : 1; /**< Bit 1: HV_pos connection failure. */
			uint16_t hv_neg_conn_failure : 1; /**< Bit 2: HV_neg connection failure. */
			uint16_t earth_conn_failure  : 1; /**< Bit 3: Earth connection failure. */
			uint16_t iso_alarm           : 1; /**< Bit 4: Isolation alarm. */
			uint16_t iso_warning         : 1; /**< Bit 5: Isolation warning. */
			uint16_t iso_outdated        : 1; /**< Bit 6: Measurement outdated. */
			uint16_t unbalance_alarm     : 1; /**< Bit 7: Unbalance alarm. */
			uint16_t undervoltage_alarm  : 1; /**< Bit 8: Undervoltage alarm. */
			uint16_t unsafe_to_start     : 1; /**< Bit 9: Unsafe to start. */
			uint16_t earthlift_open      : 1; /**< Bit 10: Earthlift open. */
			uint16_t status_reserved     : 5; /**< Bits 11-15: Reserved. */
		};
	};
	uint8_t device_activity; /**< Byte 6: `0`=Init, `1`=Normal, `2`=Self-test. */
	uint8_t reserved;        /**< Byte 7: Unused (`0xFF`). */
} IMD_GENERAL_MSG;
_Static_assert(sizeof(IMD_GENERAL_MSG) == 8U, "IMD_GENERAL_MSG must be 8 bytes");

/** Bender iso175 PGN_Info_IsolationDetail (`IMD_ISOLATION_INFO_CAN_ID = 0x18FF02F4`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t r_iso_neg;        /**< Bytes 0-1 (u16 LE): HV_neg isolation (kOhm; 65535=SNV). */
	uint16_t r_iso_pos;        /**< Bytes 2-3 (u16 LE): HV_pos isolation (kOhm; 65535=SNV). */
	uint16_t r_iso_original;   /**< Bytes 4-5 (u16 LE): Original unshifted R_iso (kOhm). */
	uint8_t iso_meas_count;    /**< Byte 6: Measurement counter. */
	uint8_t isolation_quality; /**< Byte 7: Quality (0..100 %, 255=SNV). */
} IMD_ISOLATION_INFO_MSG;
_Static_assert(sizeof(IMD_ISOLATION_INFO_MSG) == 8U, "IMD_ISOLATION_INFO_MSG must be 8 bytes");

/** Bender iso175 PGN_Info_Voltage (`IMD_VOLTAGE_CAN_ID = 0x18FF03F4`, 8B LE, Eq: `0.05*(x-32128)` V). */
typedef struct __attribute__((packed)) {
	uint16_t hv_system_voltage;
	uint16_t hv_neg_to_earth_voltage;
	uint16_t hv_pos_to_earth_voltage;
	uint8_t voltage_meas_count;
	uint8_t reserved;
} IMD_VOLTAGE_MSG;
_Static_assert(sizeof(IMD_VOLTAGE_MSG) == 8U, "IMD_VOLTAGE_MSG must be 8 bytes");

/** Bender iso175 PGN_Info_IT-System (`IMD_IT_SYSTEM_CAN_ID = 0x18FF04F4`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t capacity;            /**< Bytes 0-1 (u16 LE): Capacitance (`0.1*x` uF; 65535=SNV). */
	uint8_t capacity_meas_count;
	uint8_t unbalance;            /**< Byte 3: HV unbalance (0..100 %; 255=SNV). */
	uint8_t unbalance_meas_count;
	uint8_t reserved[3];
} IMD_IT_SYSTEM_MSG;
_Static_assert(sizeof(IMD_IT_SYSTEM_MSG) == 8U, "IMD_IT_SYSTEM_MSG must be 8 bytes");

/** Bender iso175 Read PGN Request (`IMD_PGN_REQUEST_CAN_ID = 0x18EAFF17`, mandatory 3B). */
typedef struct __attribute__((packed)) {
	uint8_t pgn_lsb; /**< `0x00`..`0x04` for DeviceInfo/General/Isolation/Voltage/IT-System. */
	uint8_t pgn_mid; /**< Always `0xFF`. */
	uint8_t pgn_msb; /**< Always `0x00`. */
} IMD_PGN_REQUEST_MSG;
_Static_assert(sizeof(IMD_PGN_REQUEST_MSG) == 3U, "IMD_PGN_REQUEST_MSG must be 3 bytes");

/* ----------------------------------------------------------------------------
 * 2.5 Inertial Sense IG-2-IMX-5 Classic CAN 2.0B Payloads (Primary Bus, LE)
 *     Matches Inertial Sense SDK `data_sets_canbus.h` (`is_can_*` structs).
 * ---------------------------------------------------------------------------- */

_Static_assert(sizeof(double) == 8U, "IEEE-754 double must be 8 bytes for IMX-5 LLA payloads");

/** IMX-5 Time (`IMX_INS_TIME_CAN_ID = 0x10000000`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t week;           /**< GPS weeks since 1980-01-06. */
	float time_of_week_ms;   /**< Time of week (ms, GMT). */
} IMX_INS_TIME_MSG;
_Static_assert(sizeof(IMX_INS_TIME_MSG) == 8U, "IMX_INS_TIME_MSG must be 8 bytes");

/** IMX-5 INS/HW Status (`IMX_INS_STATUS_CAN_ID = 0x10000001`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t ins_status; /**< INS status flags (`eInsStatusFlags`). */
	uint32_t hdw_status; /**< Hardware status flags (`eHdwStatusFlags`). */
} IMX_INS_STATUS_MSG;
_Static_assert(sizeof(IMX_INS_STATUS_MSG) == 8U, "IMX_INS_STATUS_MSG must be 8 bytes");

/** IMX-5 Euler Angles NED (`IMX_INS_EULER_CAN_ID = 0x10000002`, 6B LE, rad * 10000). */
typedef struct __attribute__((packed)) {
	int16_t roll;  /**< Roll (rad, `x / 10000`). */
	int16_t pitch; /**< Pitch (rad, `x / 10000`). */
	int16_t yaw;   /**< Yaw (rad, `x / 10000`). */
} IMX_INS_EULER_MSG;
_Static_assert(sizeof(IMX_INS_EULER_MSG) == 6U, "IMX_INS_EULER_MSG must be 6 bytes");

/** IMX-5 Body-Frame Velocity U,V,W (`IMX_INS_UVW_CAN_ID = 0x10000005`, 6B LE, m/s * 100). */
typedef struct __attribute__((packed)) {
	int16_t u; /**< Forward velocity U (m/s, `x / 100`). */
	int16_t v; /**< Right velocity V (m/s, `x / 100`). */
	int16_t w; /**< Down velocity W (m/s, `x / 100`). */
} IMX_INS_UVW_MSG;
_Static_assert(sizeof(IMX_INS_UVW_MSG) == 6U, "IMX_INS_UVW_MSG must be 6 bytes");

/** IMX-5 WGS84 Latitude (`IMX_INS_LAT_CAN_ID = 0x10000007`, 8B LE). */
typedef struct __attribute__((packed)) {
	double lat; /**< WGS84 latitude (degrees). */
} IMX_INS_LAT_MSG;
_Static_assert(sizeof(IMX_INS_LAT_MSG) == 8U, "IMX_INS_LAT_MSG must be 8 bytes");

/** IMX-5 WGS84 Longitude (`IMX_INS_LON_CAN_ID = 0x10000008`, 8B LE). */
typedef struct __attribute__((packed)) {
	double lon; /**< WGS84 longitude (degrees). */
} IMX_INS_LON_MSG;
_Static_assert(sizeof(IMX_INS_LON_MSG) == 8U, "IMX_INS_LON_MSG must be 8 bytes");

/** IMX-5 WGS84 Altitude + GNSS Status (`IMX_INS_ALT_CAN_ID = 0x10000009`, 8B LE). */
typedef struct __attribute__((packed)) {
	float alt;       /**< Height above WGS84 ellipsoid (m). */
	uint32_t status; /**< `eGnssStatus`: `[7:0]` num sats, `[15:8]` fix type, `[23:16]` flags. */
} IMX_INS_ALT_MSG;
_Static_assert(sizeof(IMX_INS_ALT_MSG) == 8U, "IMX_INS_ALT_MSG must be 8 bytes");

/** IMX-5 Dual IMU Axis (`IMX_DUAL_PX/QY/RZ_CAN_ID = 0x10000013..0x10000015`, 8B LE). */
typedef struct __attribute__((packed)) {
	int16_t theta;   /**< Angular rate (rad/s, `x / 1000`). */
	int16_t vel;     /**< Acceleration (m/s^2, `x / 100`). */
	uint32_t status; /**< IMU status (`eImuStatus`). */
} IMX_DUAL_IMU_MSG;
_Static_assert(sizeof(IMX_DUAL_IMU_MSG) == 8U, "IMX_DUAL_IMU_MSG must be 8 bytes");

/** IMX-5 Preintegrated IMU Axis (`IMX_PREINT_PX/QY/RZ_CAN_ID = 0x10000010..0x10000012`, 6B LE). */
typedef struct __attribute__((packed)) {
	int16_t theta; /**< Delta theta (rad, `x / 1000`). */
	int16_t vel;   /**< Delta velocity (m/s, `x / 100`). */
	uint16_t dt;   /**< Integration period (s, `x / 1000`). */
} IMX_PREINT_IMU_MSG;
_Static_assert(sizeof(IMX_PREINT_IMU_MSG) == 6U, "IMX_PREINT_IMU_MSG must be 6 bytes");

/** IMX-5 GNSS Position Status (`IMX_GNSS1/2_POS_CAN_ID = 0x10000016..0x10000017`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t status;   /**< `eGnssStatus` flags. */
	uint32_t cno_mean; /**< Mean satellite CNO (dBHz). */
} IMX_GNSS_POS_STATUS_MSG;
_Static_assert(sizeof(IMX_GNSS_POS_STATUS_MSG) == 8U, "IMX_GNSS_POS_STATUS_MSG must be 8 bytes");

#endif /* GRCAN_MSG_DATA_H */
