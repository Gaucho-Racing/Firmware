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
 *   verified at compile time via `_Static_assert(sizeof(...) == N, ...)` and
 *   per-field `_Static_assert(offsetof(..., field) == N, ...)` for every field
 *   permitted by C11 `offsetof` (all non-bitfield members).
 *
 * Sections:
 * - **Section 1**: Gaucho Racing GR27 native CAN payloads (`0x000..0x06A`).
 * - **Section 2**: Verified third-party vendor CAN payloads (DTI HV-500 CAN2 V2.4,
 *   2026 FSAE EV Energy Meter, Elcon HK-LF-540-14 Charger, Bender iso175 IMD,
 *   and Inertial Sense IG-2-IMX-5 classic CAN 2.0B payloads).
 */

#ifndef GRCAN_MSG_DATA_H
#define GRCAN_MSG_DATA_H

#include <stddef.h>
#include <stdint.h>

/* ============================================================================
 * SECTION 1: GAUCHO RACING GR27 NATIVE CAN PAYLOADS (Little-Endian / Intel)
 * ============================================================================ */

/* ----------------------------------------------------------------------------
 * 0x000..0x002: System / Diagnostic Messages
 * ---------------------------------------------------------------------------- */

/** Maximum payload length of Debug 2.0B (bytes 0-7 = 8 bytes). */
#define GRCAN_DEBUG_2_0B_MAX_LEN 8U

/** Debug 2.0B (`0x000`, ANY -> DEBUG, Primary/Charging, 0-8 bytes non-null-terminated ASCII). */
typedef struct __attribute__((packed)) {
	char data[GRCAN_DEBUG_2_0B_MAX_LEN];
} GRCAN_DEBUG_2_0B_MSG;
_Static_assert(sizeof(GRCAN_DEBUG_2_0B_MSG) == 8U, "GRCAN_DEBUG_2_0B_MSG must be 8 bytes");
_Static_assert(offsetof(GRCAN_DEBUG_2_0B_MSG, data) == 0U, "GRCAN_DEBUG_2_0B_MSG.data offset");

/** Maximum payload length of Debug FEFF (bytes 0-63 = 64 bytes). */
#define GRCAN_DEBUG_FEFF_MAX_LEN 64U

/** Debug FEFF (`0x001`, ANY -> DEBUG, Data CAN FD, 0-64 bytes non-null-terminated ASCII). */
typedef struct __attribute__((packed)) {
	char data[GRCAN_DEBUG_FEFF_MAX_LEN];
} GRCAN_DEBUG_FEFF_MSG;
_Static_assert(sizeof(GRCAN_DEBUG_FEFF_MSG) == 64U, "GRCAN_DEBUG_FEFF_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_DEBUG_FEFF_MSG, data) == 0U, "GRCAN_DEBUG_FEFF_MSG.data offset");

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
 * @note `power_level` valid raw range is `0..11` (`50..325 A` via `25*x + 50`).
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
			uint8_t power_level : 4; /**< Bits 8-11 (u4): Forward current | Raw: 0..11 | Scaled: 50..325 A | Eq: `25*x + 50`. */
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
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, ecu_state) == 0U, "GRCAN_ECU_STATUS_1_MSG.ecu_state offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, power_regen_level) == 1U, "GRCAN_ECU_STATUS_1_MSG.power_regen_level offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, accumulator_soc) == 2U, "GRCAN_ECU_STATUS_1_MSG.accumulator_soc offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, glv_soc) == 3U, "GRCAN_ECU_STATUS_1_MSG.glv_soc offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, vehicle_speed) == 4U, "GRCAN_ECU_STATUS_1_MSG.vehicle_speed offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_1_MSG, ts_voltage) == 6U, "GRCAN_ECU_STATUS_1_MSG.ts_voltage offset");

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
_Static_assert(offsetof(GRCAN_ECU_STATUS_2_MSG, max_cell_temp) == 0U, "GRCAN_ECU_STATUS_2_MSG.max_cell_temp offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_2_MSG, status_flags) == 1U, "GRCAN_ECU_STATUS_2_MSG.status_flags offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_2_MSG, fl_wheel_rpm) == 2U, "GRCAN_ECU_STATUS_2_MSG.fl_wheel_rpm offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_2_MSG, fr_wheel_rpm) == 4U, "GRCAN_ECU_STATUS_2_MSG.fr_wheel_rpm offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_2_MSG, rl_wheel_rpm) == 6U, "GRCAN_ECU_STATUS_2_MSG.rl_wheel_rpm offset");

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
_Static_assert(offsetof(GRCAN_ECU_STATUS_3_MSG, rr_wheel_rpm) == 0U, "GRCAN_ECU_STATUS_3_MSG.rr_wheel_rpm offset");
_Static_assert(offsetof(GRCAN_ECU_STATUS_3_MSG, inverter_rpm) == 2U, "GRCAN_ECU_STATUS_3_MSG.inverter_rpm offset");

/* ----------------------------------------------------------------------------
 * 0x007..0x011: ACU Status, Control, Config, and Cell Data
 * ---------------------------------------------------------------------------- */

/**
 * @brief ACU Status 1 (`GRCAN_ACU_STATUS_1 = 0x007`).
 * @details Bus: Primary / Charging | Route: ACU -> ALL | DLC: 8 bytes | Little-Endian.
 * @note `accumulator_current` is signed `int16_t` (`-32768..32767` -> `-327.68..327.67 A`
 *       via `0.01*x`).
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
_Static_assert(offsetof(GRCAN_ACU_STATUS_1_MSG, accumulator_voltage) == 0U, "GRCAN_ACU_STATUS_1_MSG.accumulator_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_1_MSG, ts_voltage) == 2U, "GRCAN_ACU_STATUS_1_MSG.ts_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_1_MSG, accumulator_current) == 4U, "GRCAN_ACU_STATUS_1_MSG.accumulator_current offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_1_MSG, accumulator_soc) == 6U, "GRCAN_ACU_STATUS_1_MSG.accumulator_soc offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_1_MSG, glv_soc) == 7U, "GRCAN_ACU_STATUS_1_MSG.glv_soc offset");

/**
 * @brief ACU Status 2 (`GRCAN_ACU_STATUS_2 = 0x008`).
 * @details Bus: Primary / Charging | Route: ACU -> ALL | DLC: 7 bytes | Little-Endian.
 * @note Byte 6 (`precharge_latch_flags`): LSB-first bits 0..3 are Precharge Error,
 *       IR- / Precharge, IR+, and Software Latch; bits 4..7 are reserved.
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
	/** Byte 6 (Bits 48-55): Precharge, AIR contactor, and software latch flags. */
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
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, voltage_20v) == 0U, "GRCAN_ACU_STATUS_2_MSG.voltage_20v offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, voltage_12v) == 1U, "GRCAN_ACU_STATUS_2_MSG.voltage_12v offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, sdc_voltage) == 2U, "GRCAN_ACU_STATUS_2_MSG.sdc_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, min_cell_voltage) == 3U, "GRCAN_ACU_STATUS_2_MSG.min_cell_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, max_cell_temp) == 4U, "GRCAN_ACU_STATUS_2_MSG.max_cell_temp offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, status_flags) == 5U, "GRCAN_ACU_STATUS_2_MSG.status_flags offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_2_MSG, precharge_latch_flags) == 6U, "GRCAN_ACU_STATUS_2_MSG.precharge_latch_flags offset");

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
_Static_assert(offsetof(GRCAN_ACU_STATUS_3_MSG, hv_input_voltage) == 0U, "GRCAN_ACU_STATUS_3_MSG.hv_input_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_3_MSG, hv_output_voltage) == 2U, "GRCAN_ACU_STATUS_3_MSG.hv_output_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_3_MSG, hv_input_current) == 4U, "GRCAN_ACU_STATUS_3_MSG.hv_input_current offset");
_Static_assert(offsetof(GRCAN_ACU_STATUS_3_MSG, hv_output_current) == 6U, "GRCAN_ACU_STATUS_3_MSG.hv_output_current offset");

/**
 * @brief ACU Precharge (`GRCAN_ACU_PRECHARGE = 0x00A`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU | DLC: 1 byte.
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
_Static_assert(offsetof(GRCAN_ACU_PRECHARGE_MSG, raw) == 0U, "GRCAN_ACU_PRECHARGE_MSG.raw offset");

/**
 * @brief ACU Config Charge Parameters (`GRCAN_ACU_CONFIG_CHG_PARAMS = 0x00B`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU | DLC: 4 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Bytes 0-1 (Bits 0-15, u16 LE): Target charging voltage | Scaled: 0..655.35 V | Eq: `0.01*x`. */
	uint16_t charge_voltage;
	/** Bytes 2-3 (Bits 16-31, u16 LE): Target charging current | Scaled: 0..655.35 A | Eq: `0.01*x`. */
	uint16_t charge_current;
} GRCAN_ACU_CONFIG_CHG_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_CHG_PARAMS_MSG) == 4U, "GRCAN_ACU_CONFIG_CHG_PARAMS_MSG must be 4 bytes");
_Static_assert(offsetof(GRCAN_ACU_CONFIG_CHG_PARAMS_MSG, charge_voltage) == 0U, "GRCAN_ACU_CONFIG_CHG_PARAMS_MSG.charge_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_CONFIG_CHG_PARAMS_MSG, charge_current) == 2U, "GRCAN_ACU_CONFIG_CHG_PARAMS_MSG.charge_current offset");

/**
 * @brief ACU Config Operation Parameters (`GRCAN_ACU_CONFIG_OP_PARAMS = 0x00C`).
 * @details Bus: Primary / Charging | Route: ECU/CCU -> ACU | DLC: 2 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Minimum cell voltage shutdown threshold | Scaled: 2.00..4.55 V | Eq: `0.01*x + 2`. */
	uint8_t min_cell_voltage;
	/** Byte 1 (Bits 8-15, u8): Maximum cell temp shutdown threshold | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t max_cell_temp;
} GRCAN_ACU_CONFIG_OP_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_OP_PARAMS_MSG) == 2U, "GRCAN_ACU_CONFIG_OP_PARAMS_MSG must be 2 bytes");
_Static_assert(offsetof(GRCAN_ACU_CONFIG_OP_PARAMS_MSG, min_cell_voltage) == 0U, "GRCAN_ACU_CONFIG_OP_PARAMS_MSG.min_cell_voltage offset");
_Static_assert(offsetof(GRCAN_ACU_CONFIG_OP_PARAMS_MSG, max_cell_temp) == 1U, "GRCAN_ACU_CONFIG_OP_PARAMS_MSG.max_cell_temp offset");

#define GRCAN_ACU_CELLS_PER_MSG 32U

/** Single cell voltage & temperature pair (2 bytes). */
typedef struct __attribute__((packed)) {
	/** Even byte (u8): Cell voltage | Scaled: 2.00..4.55 V | Eq: `0.01*x + 2`. */
	uint8_t voltage;
	/** Odd byte (u8): Cell temperature | Scaled: 0..63.75 deg C | Eq: `0.25*x`. */
	uint8_t temperature;
} GRCAN_ACU_CELL_ENTRY;
_Static_assert(sizeof(GRCAN_ACU_CELL_ENTRY) == 2U, "GRCAN_ACU_CELL_ENTRY must be 2 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_ENTRY, voltage) == 0U, "GRCAN_ACU_CELL_ENTRY.voltage offset");
_Static_assert(offsetof(GRCAN_ACU_CELL_ENTRY, temperature) == 1U, "GRCAN_ACU_CELL_ENTRY.temperature offset");

/** ACU Cell Data 1 (`0x00D`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 0..31. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_1_MSG) == 64U, "GRCAN_ACU_CELL_DATA_1_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_DATA_1_MSG, cells) == 0U, "GRCAN_ACU_CELL_DATA_1_MSG.cells offset");

/** ACU Cell Data 2 (`0x00E`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 32..63. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_2_MSG) == 64U, "GRCAN_ACU_CELL_DATA_2_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_DATA_2_MSG, cells) == 0U, "GRCAN_ACU_CELL_DATA_2_MSG.cells offset");

/** ACU Cell Data 3 (`0x00F`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 64..95. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_3_MSG) == 64U, "GRCAN_ACU_CELL_DATA_3_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_DATA_3_MSG, cells) == 0U, "GRCAN_ACU_CELL_DATA_3_MSG.cells offset");

/** ACU Cell Data 4 (`0x010`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 96..127. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_4_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_4_MSG) == 64U, "GRCAN_ACU_CELL_DATA_4_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_DATA_4_MSG, cells) == 0U, "GRCAN_ACU_CELL_DATA_4_MSG.cells offset");

/** ACU Cell Data 5 (`0x011`, ACU -> ALL, Data CAN FD, 64 bytes): Cells 128..159. */
typedef struct __attribute__((packed)) {
	GRCAN_ACU_CELL_ENTRY cells[GRCAN_ACU_CELLS_PER_MSG];
} GRCAN_ACU_CELL_DATA_5_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_5_MSG) == 64U, "GRCAN_ACU_CELL_DATA_5_MSG must be 64 bytes");
_Static_assert(offsetof(GRCAN_ACU_CELL_DATA_5_MSG, cells) == 0U, "GRCAN_ACU_CELL_DATA_5_MSG.cells offset");

/* ----------------------------------------------------------------------------
 * 0x013..0x017: GR Custom Inverter Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief GR Inverter Status 1 (`GRCAN_GR_INV_STATUS_1 = 0x013`).
 * @details Bus: Primary | Route: GR Inverter -> ALL | DLC: 6 bytes | Little-Endian.
 * @note `dc_current` is unsigned (`0..655.35 A`).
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
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_1_MSG, ac_current) == 0U, "GRCAN_GR_INV_STATUS_1_MSG.ac_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_1_MSG, dc_current) == 2U, "GRCAN_GR_INV_STATUS_1_MSG.dc_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_1_MSG, motor_rpm) == 4U, "GRCAN_GR_INV_STATUS_1_MSG.motor_rpm offset");

/**
 * @brief GR Inverter Status 2 (`GRCAN_GR_INV_STATUS_2 = 0x014`).
 * @details Bus: Primary | Route: GR Inverter -> ALL | DLC: 6 bytes | Little-Endian.
 * @note Retains 1-byte reserved gaps at bytes 1, 3, and 5 pending updated inverter spec.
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
	/** Byte 5 (Bits 40-47): Reserved trailing gap. */
	uint8_t reserved_2;
} GRCAN_GR_INV_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GR_INV_STATUS_2_MSG) == 6U, "GRCAN_GR_INV_STATUS_2_MSG must be 6 bytes");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, u_temperature) == 0U, "GRCAN_GR_INV_STATUS_2_MSG.u_temperature offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, reserved_0) == 1U, "GRCAN_GR_INV_STATUS_2_MSG.reserved_0 offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, v_temperature) == 2U, "GRCAN_GR_INV_STATUS_2_MSG.v_temperature offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, reserved_1) == 3U, "GRCAN_GR_INV_STATUS_2_MSG.reserved_1 offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, w_temperature) == 4U, "GRCAN_GR_INV_STATUS_2_MSG.w_temperature offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_2_MSG, reserved_2) == 5U, "GRCAN_GR_INV_STATUS_2_MSG.reserved_2 offset");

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
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_3_MSG, motor_temperature) == 0U, "GRCAN_GR_INV_STATUS_3_MSG.motor_temperature offset");
_Static_assert(offsetof(GRCAN_GR_INV_STATUS_3_MSG, fault_bits) == 1U, "GRCAN_GR_INV_STATUS_3_MSG.fault_bits offset");

/**
 * @brief GR Inverter Config (`GRCAN_GR_INV_CONFIG = 0x016`).
 * @details Bus: Primary | Route: ECU -> GR Inverter | DLC: 7 bytes | Little-Endian.
 * @note Byte 6 carries `motor_direction` in bit 0 (bits 1-7 reserved).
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
_Static_assert(offsetof(GRCAN_GR_INV_CONFIG_MSG, max_ac_current) == 0U, "GRCAN_GR_INV_CONFIG_MSG.max_ac_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_CONFIG_MSG, max_dc_current) == 2U, "GRCAN_GR_INV_CONFIG_MSG.max_dc_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_CONFIG_MSG, absolute_max_rpm_limit) == 4U, "GRCAN_GR_INV_CONFIG_MSG.absolute_max_rpm_limit offset");
_Static_assert(offsetof(GRCAN_GR_INV_CONFIG_MSG, motor_direction_byte) == 6U, "GRCAN_GR_INV_CONFIG_MSG.motor_direction_byte offset");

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
_Static_assert(offsetof(GRCAN_GR_INV_CMD_MSG, set_ac_current) == 0U, "GRCAN_GR_INV_CMD_MSG.set_ac_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_CMD_MSG, set_dc_current) == 2U, "GRCAN_GR_INV_CMD_MSG.set_dc_current offset");
_Static_assert(offsetof(GRCAN_GR_INV_CMD_MSG, rpm_limit) == 4U, "GRCAN_GR_INV_CMD_MSG.rpm_limit offset");
_Static_assert(offsetof(GRCAN_GR_INV_CMD_MSG, field_weakening) == 6U, "GRCAN_GR_INV_CMD_MSG.field_weakening offset");
_Static_assert(offsetof(GRCAN_GR_INV_CMD_MSG, enable_byte) == 7U, "GRCAN_GR_INV_CMD_MSG.enable_byte offset");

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
			uint8_t rumble_active    : 1; /**< Bit 8 (0): Light bar rumble effect active. */
			uint8_t brake_light_on   : 1; /**< Bit 9 (1): Brake light currently illuminated. */
			uint8_t flags_1_reserved : 6; /**< Bits 10-15 (2-7): Reserved (0). */
		};
	};
	/** Byte 2 (Bits 16-23, u8): Light bar green fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_green;
	/** Byte 3 (Bits 24-31, u8): Light bar red fill | Scaled: 0..100 % | Eq: `20*x/51`. */
	uint8_t percent_red;
} GRCAN_DASHPANEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_STATUS_MSG) == 4U, "GRCAN_DASHPANEL_STATUS_MSG must be 4 bytes");
_Static_assert(offsetof(GRCAN_DASHPANEL_STATUS_MSG, flags_0) == 0U, "GRCAN_DASHPANEL_STATUS_MSG.flags_0 offset");
_Static_assert(offsetof(GRCAN_DASHPANEL_STATUS_MSG, flags_1) == 1U, "GRCAN_DASHPANEL_STATUS_MSG.flags_1 offset");
_Static_assert(offsetof(GRCAN_DASHPANEL_STATUS_MSG, percent_green) == 2U, "GRCAN_DASHPANEL_STATUS_MSG.percent_green offset");
_Static_assert(offsetof(GRCAN_DASHPANEL_STATUS_MSG, percent_red) == 3U, "GRCAN_DASHPANEL_STATUS_MSG.percent_red offset");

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
_Static_assert(offsetof(GRCAN_DASHPANEL_CMD_MSG, flags) == 0U, "GRCAN_DASHPANEL_CMD_MSG.flags offset");
_Static_assert(offsetof(GRCAN_DASHPANEL_CMD_MSG, percent_green) == 1U, "GRCAN_DASHPANEL_CMD_MSG.percent_green offset");
_Static_assert(offsetof(GRCAN_DASHPANEL_CMD_MSG, percent_red) == 2U, "GRCAN_DASHPANEL_CMD_MSG.percent_red offset");

/**
 * @brief Steering Wheel Status (`GRCAN_STEERING_WHEEL_STATUS = 0x022`).
 * @details Bus: Primary | Route: Steering Wheel -> ECU | DLC: 2 bytes | Little-Endian.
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
_Static_assert(offsetof(GRCAN_STEERING_WHEEL_STATUS_MSG, buttons) == 0U, "GRCAN_STEERING_WHEEL_STATUS_MSG.buttons offset");
_Static_assert(offsetof(GRCAN_STEERING_WHEEL_STATUS_MSG, dials) == 1U, "GRCAN_STEERING_WHEEL_STATUS_MSG.dials offset");

/* ----------------------------------------------------------------------------
 * 0x02E..0x02F: ECU Data Bus Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief ECU Data (`GRCAN_ECU_DATA = 0x02E`).
 * @details Bus: Data (CAN FD) | Route: ECU -> ALL | DLC: 8 bytes | Little-Endian.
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
_Static_assert(offsetof(GRCAN_ECU_DATA_MSG, brake_f) == 0U, "GRCAN_ECU_DATA_MSG.brake_f offset");
_Static_assert(offsetof(GRCAN_ECU_DATA_MSG, brake_r) == 2U, "GRCAN_ECU_DATA_MSG.brake_r offset");
_Static_assert(offsetof(GRCAN_ECU_DATA_MSG, apps_1_percentage) == 4U, "GRCAN_ECU_DATA_MSG.apps_1_percentage offset");
_Static_assert(offsetof(GRCAN_ECU_DATA_MSG, apps_2_percentage) == 5U, "GRCAN_ECU_DATA_MSG.apps_2_percentage offset");
_Static_assert(offsetof(GRCAN_ECU_DATA_MSG, steering_angle_raw) == 6U, "GRCAN_ECU_DATA_MSG.steering_angle_raw offset");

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
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, brake_bse_min) == 0U, "GRCAN_ECU_CONFIG_MSG.brake_bse_min offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, bms_min_threshold) == 1U, "GRCAN_ECU_CONFIG_MSG.bms_min_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, bms_max_threshold) == 2U, "GRCAN_ECU_CONFIG_MSG.bms_max_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, imd_min_threshold) == 3U, "GRCAN_ECU_CONFIG_MSG.imd_min_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, imd_max_threshold) == 4U, "GRCAN_ECU_CONFIG_MSG.imd_max_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, bspd_min_threshold) == 5U, "GRCAN_ECU_CONFIG_MSG.bspd_min_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, bspd_max_threshold) == 6U, "GRCAN_ECU_CONFIG_MSG.bspd_max_threshold offset");
_Static_assert(offsetof(GRCAN_ECU_CONFIG_MSG, max_precharge_time) == 7U, "GRCAN_ECU_CONFIG_MSG.max_precharge_time offset");

/* ----------------------------------------------------------------------------
 * 0x051..0x052: Chassis & Aero Sensor Messages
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
_Static_assert(offsetof(GRCAN_SUSPENSION_DATA_MSG, raw) == 0U, "GRCAN_SUSPENSION_DATA_MSG.raw offset");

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
_Static_assert(offsetof(GRCAN_INBOARD_DATA_MSG, distance) == 0U, "GRCAN_INBOARD_DATA_MSG.distance offset");
_Static_assert(offsetof(GRCAN_INBOARD_DATA_MSG, sigma) == 2U, "GRCAN_INBOARD_DATA_MSG.sigma offset");
_Static_assert(offsetof(GRCAN_INBOARD_DATA_MSG, validity_mapping) == 4U, "GRCAN_INBOARD_DATA_MSG.validity_mapping offset");

/* ----------------------------------------------------------------------------
 * 0x060..0x06A: Pedal, Outboard, GLVPD, RTD Speaker, and Radio Messages
 * ---------------------------------------------------------------------------- */

/**
 * @brief Accelerator Pedal Position (`GRCAN_ACCELERATOR_PEDAL_POSITION = 0x060`).
 * @details Bus: Primary | Route: PSC -> ECU | DLC: 3 bytes | Little-Endian.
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
_Static_assert(offsetof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG, apps_1_percentage) == 0U, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG.apps_1_percentage offset");
_Static_assert(offsetof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG, apps_2_percentage) == 1U, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG.apps_2_percentage offset");
_Static_assert(offsetof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG, fault_flags) == 2U, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG.fault_flags offset");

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
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, accel_x) == 0U, "GRCAN_OUTBOARD_DATA_MSG.accel_x offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, accel_y) == 2U, "GRCAN_OUTBOARD_DATA_MSG.accel_y offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, accel_z) == 4U, "GRCAN_OUTBOARD_DATA_MSG.accel_z offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, gyro_x) == 6U, "GRCAN_OUTBOARD_DATA_MSG.gyro_x offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, gyro_y) == 8U, "GRCAN_OUTBOARD_DATA_MSG.gyro_y offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, gyro_z) == 10U, "GRCAN_OUTBOARD_DATA_MSG.gyro_z offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, wheel_speed) == 12U, "GRCAN_OUTBOARD_DATA_MSG.wheel_speed offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, status_flags) == 14U, "GRCAN_OUTBOARD_DATA_MSG.status_flags offset");
_Static_assert(offsetof(GRCAN_OUTBOARD_DATA_MSG, reserved) == 15U, "GRCAN_OUTBOARD_DATA_MSG.reserved offset");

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
_Static_assert(offsetof(GRCAN_GLVPD_CMD_MSG, efuse_enable_mask) == 0U, "GRCAN_GLVPD_CMD_MSG.efuse_enable_mask offset");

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
_Static_assert(offsetof(GRCAN_GLVPD_INPUT_STATUS_MSG, input_current) == 0U, "GRCAN_GLVPD_INPUT_STATUS_MSG.input_current offset");
_Static_assert(offsetof(GRCAN_GLVPD_INPUT_STATUS_MSG, input_voltage) == 2U, "GRCAN_GLVPD_INPUT_STATUS_MSG.input_voltage offset");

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
_Static_assert(offsetof(GRCAN_RTD_SPEAKER_CMD_MSG, file_index) == 0U, "GRCAN_RTD_SPEAKER_CMD_MSG.file_index offset");
_Static_assert(offsetof(GRCAN_RTD_SPEAKER_CMD_MSG, control) == 1U, "GRCAN_RTD_SPEAKER_CMD_MSG.control offset");

/**
 * @brief RTD Speaker Status (`GRCAN_RTD_SPEAKER_STATUS = 0x065`).
 * @details Bus: Primary | Route: RTD Speaker -> ECU | DLC: 2 bytes | Little-Endian.
 */
typedef struct __attribute__((packed)) {
	/** Byte 0 (Bits 0-7, u8): Currently playing audio file index (0 = not playing). */
	uint8_t file_index;
	/** Byte 1 (Bits 8-15): Duration and file-not-found flag. */
	union {
		uint8_t status;
		__extension__ struct __attribute__((packed)) {
			uint8_t duration  : 7; /**< Bits 8-14 (u7): Audio duration (0=longer) | Scaled: 0..12.7 s | Eq: `0.1*x`. */
			uint8_t not_found : 1; /**< Bit 15 (7): Last requested audio file not found. */
		};
	};
} GRCAN_RTD_SPEAKER_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_STATUS_MSG) == 2U, "GRCAN_RTD_SPEAKER_STATUS_MSG must be 2 bytes");
_Static_assert(offsetof(GRCAN_RTD_SPEAKER_STATUS_MSG, file_index) == 0U, "GRCAN_RTD_SPEAKER_STATUS_MSG.file_index offset");
_Static_assert(offsetof(GRCAN_RTD_SPEAKER_STATUS_MSG, status) == 1U, "GRCAN_RTD_SPEAKER_STATUS_MSG.status offset");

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
_Static_assert(offsetof(GRCAN_GLVPD_RAIL_ENTRY, raw) == 0U, "GRCAN_GLVPD_RAIL_ENTRY.raw offset");

/** GLVPD Rail Status 1 (`0x066`, GLVPD 1 -> DEBUG, Primary, 8 bytes): eFuses 1..4 on MCU 1. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_1_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_1_MSG must be 8 bytes");
_Static_assert(offsetof(GRCAN_GLVPD_RAIL_STATUS_1_MSG, rails) == 0U, "GRCAN_GLVPD_RAIL_STATUS_1_MSG.rails offset");

/** GLVPD Rail Status 2 (`0x067`, GLVPD 2 -> DEBUG, Primary, 8 bytes): eFuses 5..8 on MCU 2. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_2_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_2_MSG must be 8 bytes");
_Static_assert(offsetof(GRCAN_GLVPD_RAIL_STATUS_2_MSG, rails) == 0U, "GRCAN_GLVPD_RAIL_STATUS_2_MSG.rails offset");

/** GLVPD Rail Status 3 (`0x068`, GLVPD 3 -> DEBUG, Primary, 8 bytes): eFuses 9..12 on MCU 3. */
typedef struct __attribute__((packed)) {
	GRCAN_GLVPD_RAIL_ENTRY rails[4];
} GRCAN_GLVPD_RAIL_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_3_MSG) == 8U, "GRCAN_GLVPD_RAIL_STATUS_3_MSG must be 8 bytes");
_Static_assert(offsetof(GRCAN_GLVPD_RAIL_STATUS_3_MSG, rails) == 0U, "GRCAN_GLVPD_RAIL_STATUS_3_MSG.rails offset");

/**
 * @brief Radio Command (`GRCAN_RADIO_CMD = 0x069`).
 * @details Bus: Primary | Route: Steering Wheel -> Radio | DLC: 1 byte | Little-Endian.
 */
typedef union {
	uint8_t raw;
	__extension__ struct __attribute__((packed)) {
		uint8_t transmit   : 1; /**< Bit 0: 0 = not transmitting, 1 = transmit / PTT active. */
		uint8_t timeout_cs : 7; /**< Bits 1-7 (u7): Active TX timeout in centiseconds (0 = default, 1..127 = 0.01..1.27 s, Eq: `0.01*x` s). */
	};
} GRCAN_RADIO_CMD_MSG;
_Static_assert(sizeof(GRCAN_RADIO_CMD_MSG) == 1U, "GRCAN_RADIO_CMD_MSG must be 1 byte");
_Static_assert(offsetof(GRCAN_RADIO_CMD_MSG, raw) == 0U, "GRCAN_RADIO_CMD_MSG.raw offset");

/**
 * @brief Radio Status (`GRCAN_RADIO_STATUS = 0x06A`).
 * @details Bus: Primary | Route: Radio -> Steering Wheel | DLC: 1 byte | Little-Endian.
 */
typedef union {
	uint8_t raw;
	__extension__ struct __attribute__((packed)) {
		uint8_t message_ptt : 1; /**< Bit 0: Radio on/transmitting (bool, 0 = off, 1 = on). */
		uint8_t time_on     : 7; /**< Bits 1-7 (u7): How long radio has been on | Scaled: 0..381 s | Eq: `3*x` s. */
	};
} GRCAN_RADIO_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RADIO_STATUS_MSG) == 1U, "GRCAN_RADIO_STATUS_MSG must be 1 byte");
_Static_assert(offsetof(GRCAN_RADIO_STATUS_MSG, raw) == 0U, "GRCAN_RADIO_STATUS_MSG.raw offset");

/* ============================================================================
 * SECTION 2: VERIFIED THIRD-PARTY VENDOR CAN PAYLOADS
 * ============================================================================ */

/* ----------------------------------------------------------------------------
 * 2.1 DTI HV-500 Inverter — CAN2 Map V2.4 (Node ID 0x16, Primary Bus)
 *     29-bit Extended | BIG-ENDIAN (Motorola)
 *     Multi-byte fields use explicit `_be[]` byte arrays to prevent endian bugs.
 * ---------------------------------------------------------------------------- */

/** DTI V2.4 Data 1 (`DTI_DATA_1_CAN_ID = 0x00002016`, 8B BE): Motion & DC voltage. */
typedef struct __attribute__((packed)) {
	uint8_t erpm_be[4];          /**< Bytes 0-3 (i32 BE): Electrical RPM (`Motor RPM * pole_pairs`). */
	uint8_t duty_cycle_be[2];    /**< Bytes 4-5 (i16 BE): Duty cycle | Scale: `0.1*x` %. */
	uint8_t input_voltage_be[2]; /**< Bytes 6-7 (i16 BE): DC link voltage | Scale: `1*x` V. */
} DTI_DATA_1_MSG;
_Static_assert(sizeof(DTI_DATA_1_MSG) == 8U, "DTI_DATA_1_MSG must be 8 bytes");
_Static_assert(offsetof(DTI_DATA_1_MSG, erpm_be) == 0U, "DTI_DATA_1_MSG.erpm_be offset");
_Static_assert(offsetof(DTI_DATA_1_MSG, duty_cycle_be) == 4U, "DTI_DATA_1_MSG.duty_cycle_be offset");
_Static_assert(offsetof(DTI_DATA_1_MSG, input_voltage_be) == 6U, "DTI_DATA_1_MSG.input_voltage_be offset");

/** DTI V2.4 Data 2 (`DTI_DATA_2_CAN_ID = 0x00002116`, 8B BE): AC & DC currents. */
typedef struct __attribute__((packed)) {
	uint8_t ac_current_be[2]; /**< Bytes 0-1 (i16 BE): Motor AC current | Scale: `0.1*x` Apk. */
	uint8_t dc_current_be[2]; /**< Bytes 2-3 (i16 BE): DC bus current | Scale: `0.1*x` Adc. */
	uint8_t reserved[4];      /**< Bytes 4-7: Unused (`0xFF`). */
} DTI_DATA_2_MSG;
_Static_assert(sizeof(DTI_DATA_2_MSG) == 8U, "DTI_DATA_2_MSG must be 8 bytes");
_Static_assert(offsetof(DTI_DATA_2_MSG, ac_current_be) == 0U, "DTI_DATA_2_MSG.ac_current_be offset");
_Static_assert(offsetof(DTI_DATA_2_MSG, dc_current_be) == 2U, "DTI_DATA_2_MSG.dc_current_be offset");
_Static_assert(offsetof(DTI_DATA_2_MSG, reserved) == 4U, "DTI_DATA_2_MSG.reserved offset");

/** DTI V2.4 Data 3 (`DTI_DATA_3_CAN_ID = 0x00002216`, 8B BE): Temperatures & fault code. */
typedef struct __attribute__((packed)) {
	uint8_t controller_temp_be[2]; /**< Bytes 0-1 (i16 BE): Inverter temp | Scale: `0.1*x` deg C. */
	uint8_t motor_temp_be[2];      /**< Bytes 2-3 (i16 BE): Motor temp | Scale: `0.1*x` deg C. */
	uint8_t fault_code;            /**< Byte 4 (u8): Active fault (`0x00` = none, `0x01..0x0A` per DTI V2.4). */
	uint8_t reserved[3];           /**< Bytes 5-7: Unused (`0xFF`). */
} DTI_DATA_3_MSG;
_Static_assert(sizeof(DTI_DATA_3_MSG) == 8U, "DTI_DATA_3_MSG must be 8 bytes");
_Static_assert(offsetof(DTI_DATA_3_MSG, controller_temp_be) == 0U, "DTI_DATA_3_MSG.controller_temp_be offset");
_Static_assert(offsetof(DTI_DATA_3_MSG, motor_temp_be) == 2U, "DTI_DATA_3_MSG.motor_temp_be offset");
_Static_assert(offsetof(DTI_DATA_3_MSG, fault_code) == 4U, "DTI_DATA_3_MSG.fault_code offset");
_Static_assert(offsetof(DTI_DATA_3_MSG, reserved) == 5U, "DTI_DATA_3_MSG.reserved offset");

/** DTI V2.4 Data 4 (`DTI_DATA_4_CAN_ID = 0x00002316`, 8B BE): FOC Id & Iq. */
typedef struct __attribute__((packed)) {
	uint8_t foc_id_be[4]; /**< Bytes 0-3 (i32 BE): FOC Id | Scale: `0.01*x` Apk. */
	uint8_t foc_iq_be[4]; /**< Bytes 4-7 (i32 BE): FOC Iq | Scale: `0.01*x` Apk. */
} DTI_DATA_4_MSG;
_Static_assert(sizeof(DTI_DATA_4_MSG) == 8U, "DTI_DATA_4_MSG must be 8 bytes");
_Static_assert(offsetof(DTI_DATA_4_MSG, foc_id_be) == 0U, "DTI_DATA_4_MSG.foc_id_be offset");
_Static_assert(offsetof(DTI_DATA_4_MSG, foc_iq_be) == 4U, "DTI_DATA_4_MSG.foc_iq_be offset");

/** DTI V2.4 Data 5 (`DTI_DATA_5_CAN_ID = 0x00002416`, 8B): Inputs, drive enable, limits, map version. */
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
	/** Byte 4: Active limiter flags (bits 32-39 per DTI V2.4). */
	union {
		uint8_t limit_flags_hi;
		__extension__ struct __attribute__((packed)) {
			uint8_t capacitor_temp_limit   : 1; /**< Bit 32 (0): Capacitor temp limit active. */
			uint8_t dc_current_limit       : 1; /**< Bit 33 (1): DC current limit active. */
			uint8_t drive_enable_limit     : 1; /**< Bit 34 (2): Drive enable limit active. */
			uint8_t igbt_accel_temp_limit  : 1; /**< Bit 35 (3): IGBT acceleration temp limit active. */
			uint8_t igbt_temp_limit        : 1; /**< Bit 36 (4): IGBT temp limit active. */
			uint8_t input_voltage_limit    : 1; /**< Bit 37 (5): Input voltage limit active. */
			uint8_t motor_accel_temp_limit : 1; /**< Bit 38 (6): Motor acceleration temp limit active. */
			uint8_t motor_temp_limit       : 1; /**< Bit 39 (7): Motor temp limit active. */
		};
	};
	/** Byte 5: Active limiter flags (bits 40-47 per DTI V2.4). */
	union {
		uint8_t limit_flags_lo;
		__extension__ struct __attribute__((packed)) {
			uint8_t rpm_min_limit     : 1; /**< Bit 40 (0): RPM min limit active. */
			uint8_t rpm_max_limit     : 1; /**< Bit 41 (1): RPM max limit active. */
			uint8_t power_limit       : 1; /**< Bit 42 (2): Power limit active. */
			uint8_t limit_lo_reserved : 5; /**< Bits 43-47 (3-7): Reserved (0). */
		};
	};
	uint8_t reserved;        /**< Byte 6: Unused (`0xFF`). */
	uint8_t can_map_version; /**< Byte 7 (u8): Active CAN2 map version (`24` = V2.4). */
} DTI_DATA_5_MSG;
_Static_assert(sizeof(DTI_DATA_5_MSG) == 8U, "DTI_DATA_5_MSG must be 8 bytes");
_Static_assert(offsetof(DTI_DATA_5_MSG, throttle_pct) == 0U, "DTI_DATA_5_MSG.throttle_pct offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, brake_pct) == 1U, "DTI_DATA_5_MSG.brake_pct offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, digital_io) == 2U, "DTI_DATA_5_MSG.digital_io offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, drive_enable) == 3U, "DTI_DATA_5_MSG.drive_enable offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, limit_flags_hi) == 4U, "DTI_DATA_5_MSG.limit_flags_hi offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, limit_flags_lo) == 5U, "DTI_DATA_5_MSG.limit_flags_lo offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, reserved) == 6U, "DTI_DATA_5_MSG.reserved offset");
_Static_assert(offsetof(DTI_DATA_5_MSG, can_map_version) == 7U, "DTI_DATA_5_MSG.can_map_version offset");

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
_Static_assert(offsetof(EM_MEAS_MSG, current_a) == 0U, "EM_MEAS_MSG.current_a offset");
_Static_assert(offsetof(EM_MEAS_MSG, voltage_v) == 4U, "EM_MEAS_MSG.voltage_v offset");

/** FSAE EM Team Data 1 (`EM_TEAM_DATA_1_CAN_ID = 0x30D`, 11-bit Std, 8B LE, Optional). */
typedef struct __attribute__((packed)) {
	int32_t team_signal_1;
	int32_t team_signal_2;
} EM_TEAM_DATA_1_MSG;
_Static_assert(sizeof(EM_TEAM_DATA_1_MSG) == 8U, "EM_TEAM_DATA_1_MSG must be 8 bytes");
_Static_assert(offsetof(EM_TEAM_DATA_1_MSG, team_signal_1) == 0U, "EM_TEAM_DATA_1_MSG.team_signal_1 offset");
_Static_assert(offsetof(EM_TEAM_DATA_1_MSG, team_signal_2) == 4U, "EM_TEAM_DATA_1_MSG.team_signal_2 offset");

/** FSAE EM Team Data 2 (`EM_TEAM_DATA_2_CAN_ID = 0x30E`, 11-bit Std, 8B LE, Optional). */
typedef struct __attribute__((packed)) {
	int32_t team_signal_3;
	int32_t team_signal_4;
} EM_TEAM_DATA_2_MSG;
_Static_assert(sizeof(EM_TEAM_DATA_2_MSG) == 8U, "EM_TEAM_DATA_2_MSG must be 8 bytes");
_Static_assert(offsetof(EM_TEAM_DATA_2_MSG, team_signal_3) == 0U, "EM_TEAM_DATA_2_MSG.team_signal_3 offset");
_Static_assert(offsetof(EM_TEAM_DATA_2_MSG, team_signal_4) == 4U, "EM_TEAM_DATA_2_MSG.team_signal_4 offset");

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
_Static_assert(offsetof(EM_STATUS_MSG, status_flags) == 0U, "EM_STATUS_MSG.status_flags offset");
_Static_assert(offsetof(EM_STATUS_MSG, energy_whr) == 1U, "EM_STATUS_MSG.energy_whr offset");
_Static_assert(offsetof(EM_STATUS_MSG, reserved) == 5U, "EM_STATUS_MSG.reserved offset");

/** FSAE EM Temperature (`EM_TEMP_CAN_ID = 0x60D`, 11-bit Std, ACU -> EM REQUIRED >= 4 Hz, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t max_cell_temp; /**< Bytes 0-1 (u16 LE): Max cell temp | Eq: `0.1*x` deg C. */
	uint16_t min_cell_temp; /**< Bytes 2-3 (u16 LE): Min cell temp | Eq: `0.1*x` deg C. */
	uint16_t avg_cell_temp; /**< Bytes 4-5 (u16 LE): Avg cell temp | Eq: `0.1*x` deg C. */
	uint8_t reserved[2];    /**< Bytes 6-7: Unused (`0x00`). */
} EM_TEMP_MSG;
_Static_assert(sizeof(EM_TEMP_MSG) == 8U, "EM_TEMP_MSG must be 8 bytes");
_Static_assert(offsetof(EM_TEMP_MSG, max_cell_temp) == 0U, "EM_TEMP_MSG.max_cell_temp offset");
_Static_assert(offsetof(EM_TEMP_MSG, min_cell_temp) == 2U, "EM_TEMP_MSG.min_cell_temp offset");
_Static_assert(offsetof(EM_TEMP_MSG, avg_cell_temp) == 4U, "EM_TEMP_MSG.avg_cell_temp offset");
_Static_assert(offsetof(EM_TEMP_MSG, reserved) == 6U, "EM_TEMP_MSG.reserved offset");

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
_Static_assert(offsetof(CHARGER_CONTROL_MSG, max_voltage_hi) == 0U, "CHARGER_CONTROL_MSG.max_voltage_hi offset");
_Static_assert(offsetof(CHARGER_CONTROL_MSG, max_voltage_lo) == 1U, "CHARGER_CONTROL_MSG.max_voltage_lo offset");
_Static_assert(offsetof(CHARGER_CONTROL_MSG, max_current_hi) == 2U, "CHARGER_CONTROL_MSG.max_current_hi offset");
_Static_assert(offsetof(CHARGER_CONTROL_MSG, max_current_lo) == 3U, "CHARGER_CONTROL_MSG.max_current_lo offset");
_Static_assert(offsetof(CHARGER_CONTROL_MSG, control) == 4U, "CHARGER_CONTROL_MSG.control offset");
_Static_assert(offsetof(CHARGER_CONTROL_MSG, reserved) == 5U, "CHARGER_CONTROL_MSG.reserved offset");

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
_Static_assert(offsetof(CHARGER_DATA_MSG, output_voltage_hi) == 0U, "CHARGER_DATA_MSG.output_voltage_hi offset");
_Static_assert(offsetof(CHARGER_DATA_MSG, output_voltage_lo) == 1U, "CHARGER_DATA_MSG.output_voltage_lo offset");
_Static_assert(offsetof(CHARGER_DATA_MSG, output_current_hi) == 2U, "CHARGER_DATA_MSG.output_current_hi offset");
_Static_assert(offsetof(CHARGER_DATA_MSG, output_current_lo) == 3U, "CHARGER_DATA_MSG.output_current_lo offset");
_Static_assert(offsetof(CHARGER_DATA_MSG, status_flags) == 4U, "CHARGER_DATA_MSG.status_flags offset");
_Static_assert(offsetof(CHARGER_DATA_MSG, reserved) == 5U, "CHARGER_DATA_MSG.reserved offset");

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
_Static_assert(offsetof(IMD_GENERAL_MSG, r_iso_corrected) == 0U, "IMD_GENERAL_MSG.r_iso_corrected offset");
_Static_assert(offsetof(IMD_GENERAL_MSG, r_iso_status) == 2U, "IMD_GENERAL_MSG.r_iso_status offset");
_Static_assert(offsetof(IMD_GENERAL_MSG, iso_meas_count) == 3U, "IMD_GENERAL_MSG.iso_meas_count offset");
_Static_assert(offsetof(IMD_GENERAL_MSG, status_warnings_alarms) == 4U, "IMD_GENERAL_MSG.status_warnings_alarms offset");
_Static_assert(offsetof(IMD_GENERAL_MSG, device_activity) == 6U, "IMD_GENERAL_MSG.device_activity offset");
_Static_assert(offsetof(IMD_GENERAL_MSG, reserved) == 7U, "IMD_GENERAL_MSG.reserved offset");

/** Bender iso175 PGN_Info_IsolationDetail (`IMD_ISOLATION_INFO_CAN_ID = 0x18FF02F4`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t r_iso_neg;        /**< Bytes 0-1 (u16 LE): HV_neg isolation (kOhm; 65535=SNV). */
	uint16_t r_iso_pos;        /**< Bytes 2-3 (u16 LE): HV_pos isolation (kOhm; 65535=SNV). */
	uint16_t r_iso_original;   /**< Bytes 4-5 (u16 LE): Original unshifted R_iso (kOhm). */
	uint8_t iso_meas_count;    /**< Byte 6: Measurement counter. */
	uint8_t isolation_quality; /**< Byte 7: Quality (0..100 %, 255=SNV). */
} IMD_ISOLATION_INFO_MSG;
_Static_assert(sizeof(IMD_ISOLATION_INFO_MSG) == 8U, "IMD_ISOLATION_INFO_MSG must be 8 bytes");
_Static_assert(offsetof(IMD_ISOLATION_INFO_MSG, r_iso_neg) == 0U, "IMD_ISOLATION_INFO_MSG.r_iso_neg offset");
_Static_assert(offsetof(IMD_ISOLATION_INFO_MSG, r_iso_pos) == 2U, "IMD_ISOLATION_INFO_MSG.r_iso_pos offset");
_Static_assert(offsetof(IMD_ISOLATION_INFO_MSG, r_iso_original) == 4U, "IMD_ISOLATION_INFO_MSG.r_iso_original offset");
_Static_assert(offsetof(IMD_ISOLATION_INFO_MSG, iso_meas_count) == 6U, "IMD_ISOLATION_INFO_MSG.iso_meas_count offset");
_Static_assert(offsetof(IMD_ISOLATION_INFO_MSG, isolation_quality) == 7U, "IMD_ISOLATION_INFO_MSG.isolation_quality offset");

/** Bender iso175 PGN_Info_Voltage (`IMD_VOLTAGE_CAN_ID = 0x18FF03F4`, 8B LE, Eq: `0.05*(x-32128)` V). */
typedef struct __attribute__((packed)) {
	uint16_t hv_system_voltage;
	uint16_t hv_neg_to_earth_voltage;
	uint16_t hv_pos_to_earth_voltage;
	uint8_t voltage_meas_count;
	uint8_t reserved;
} IMD_VOLTAGE_MSG;
_Static_assert(sizeof(IMD_VOLTAGE_MSG) == 8U, "IMD_VOLTAGE_MSG must be 8 bytes");
_Static_assert(offsetof(IMD_VOLTAGE_MSG, hv_system_voltage) == 0U, "IMD_VOLTAGE_MSG.hv_system_voltage offset");
_Static_assert(offsetof(IMD_VOLTAGE_MSG, hv_neg_to_earth_voltage) == 2U, "IMD_VOLTAGE_MSG.hv_neg_to_earth_voltage offset");
_Static_assert(offsetof(IMD_VOLTAGE_MSG, hv_pos_to_earth_voltage) == 4U, "IMD_VOLTAGE_MSG.hv_pos_to_earth_voltage offset");
_Static_assert(offsetof(IMD_VOLTAGE_MSG, voltage_meas_count) == 6U, "IMD_VOLTAGE_MSG.voltage_meas_count offset");
_Static_assert(offsetof(IMD_VOLTAGE_MSG, reserved) == 7U, "IMD_VOLTAGE_MSG.reserved offset");

/** Bender iso175 PGN_Info_IT-System (`IMD_IT_SYSTEM_CAN_ID = 0x18FF04F4`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint16_t capacity;            /**< Bytes 0-1 (u16 LE): Capacitance (`0.1*x` uF; 65535=SNV). */
	uint8_t capacity_meas_count;
	uint8_t unbalance;            /**< Byte 3: HV unbalance (0..100 %; 255=SNV). */
	uint8_t unbalance_meas_count;
	uint8_t reserved[3];
} IMD_IT_SYSTEM_MSG;
_Static_assert(sizeof(IMD_IT_SYSTEM_MSG) == 8U, "IMD_IT_SYSTEM_MSG must be 8 bytes");
_Static_assert(offsetof(IMD_IT_SYSTEM_MSG, capacity) == 0U, "IMD_IT_SYSTEM_MSG.capacity offset");
_Static_assert(offsetof(IMD_IT_SYSTEM_MSG, capacity_meas_count) == 2U, "IMD_IT_SYSTEM_MSG.capacity_meas_count offset");
_Static_assert(offsetof(IMD_IT_SYSTEM_MSG, unbalance) == 3U, "IMD_IT_SYSTEM_MSG.unbalance offset");
_Static_assert(offsetof(IMD_IT_SYSTEM_MSG, unbalance_meas_count) == 4U, "IMD_IT_SYSTEM_MSG.unbalance_meas_count offset");
_Static_assert(offsetof(IMD_IT_SYSTEM_MSG, reserved) == 5U, "IMD_IT_SYSTEM_MSG.reserved offset");

/** Bender iso175 Read PGN Request (`IMD_PGN_REQUEST_CAN_ID = 0x18EAFF17`, mandatory 3B). */
typedef struct __attribute__((packed)) {
	uint8_t pgn_lsb; /**< `0x00`..`0x04` for DeviceInfo/General/Isolation/Voltage/IT-System. */
	uint8_t pgn_mid; /**< Always `0xFF`. */
	uint8_t pgn_msb; /**< Always `0x00`. */
} IMD_PGN_REQUEST_MSG;
_Static_assert(sizeof(IMD_PGN_REQUEST_MSG) == 3U, "IMD_PGN_REQUEST_MSG must be 3 bytes");
_Static_assert(offsetof(IMD_PGN_REQUEST_MSG, pgn_lsb) == 0U, "IMD_PGN_REQUEST_MSG.pgn_lsb offset");
_Static_assert(offsetof(IMD_PGN_REQUEST_MSG, pgn_mid) == 1U, "IMD_PGN_REQUEST_MSG.pgn_mid offset");
_Static_assert(offsetof(IMD_PGN_REQUEST_MSG, pgn_msb) == 2U, "IMD_PGN_REQUEST_MSG.pgn_msb offset");

/* ----------------------------------------------------------------------------
 * 2.5 Inertial Sense IG-2-IMX-5 Classic CAN 2.0B Payloads (Primary Bus, LE)
 *     Matches Inertial Sense SDK `data_sets_canbus.h` (`is_can_*` structs).
 * ---------------------------------------------------------------------------- */

_Static_assert(sizeof(double) == 8U, "IEEE-754 double must be 8 bytes for IMX-5 LLA payloads");

/** IMX-5 Time (`IMX_INS_TIME_CAN_ID = 0x10000000`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t week;         /**< GPS weeks since 1980-01-06. */
	float time_of_week_ms; /**< Time of week (ms, GMT). */
} IMX_INS_TIME_MSG;
_Static_assert(sizeof(IMX_INS_TIME_MSG) == 8U, "IMX_INS_TIME_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_INS_TIME_MSG, week) == 0U, "IMX_INS_TIME_MSG.week offset");
_Static_assert(offsetof(IMX_INS_TIME_MSG, time_of_week_ms) == 4U, "IMX_INS_TIME_MSG.time_of_week_ms offset");

/** IMX-5 INS/HW Status (`IMX_INS_STATUS_CAN_ID = 0x10000001`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t ins_status; /**< INS status flags (`eInsStatusFlags`). */
	uint32_t hdw_status; /**< Hardware status flags (`eHdwStatusFlags`). */
} IMX_INS_STATUS_MSG;
_Static_assert(sizeof(IMX_INS_STATUS_MSG) == 8U, "IMX_INS_STATUS_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_INS_STATUS_MSG, ins_status) == 0U, "IMX_INS_STATUS_MSG.ins_status offset");
_Static_assert(offsetof(IMX_INS_STATUS_MSG, hdw_status) == 4U, "IMX_INS_STATUS_MSG.hdw_status offset");

/** IMX-5 Euler Angles NED (`IMX_INS_EULER_CAN_ID = 0x10000002`, 6B LE, rad * 10000). */
typedef struct __attribute__((packed)) {
	int16_t roll;  /**< Roll (rad, `x / 10000`). */
	int16_t pitch; /**< Pitch (rad, `x / 10000`). */
	int16_t yaw;   /**< Yaw (rad, `x / 10000`). */
} IMX_INS_EULER_MSG;
_Static_assert(sizeof(IMX_INS_EULER_MSG) == 6U, "IMX_INS_EULER_MSG must be 6 bytes");
_Static_assert(offsetof(IMX_INS_EULER_MSG, roll) == 0U, "IMX_INS_EULER_MSG.roll offset");
_Static_assert(offsetof(IMX_INS_EULER_MSG, pitch) == 2U, "IMX_INS_EULER_MSG.pitch offset");
_Static_assert(offsetof(IMX_INS_EULER_MSG, yaw) == 4U, "IMX_INS_EULER_MSG.yaw offset");

/** IMX-5 Body-Frame Velocity U,V,W (`IMX_INS_UVW_CAN_ID = 0x10000005`, 6B LE, m/s * 100). */
typedef struct __attribute__((packed)) {
	int16_t u; /**< Forward velocity U (m/s, `x / 100`). */
	int16_t v; /**< Right velocity V (m/s, `x / 100`). */
	int16_t w; /**< Down velocity W (m/s, `x / 100`). */
} IMX_INS_UVW_MSG;
_Static_assert(sizeof(IMX_INS_UVW_MSG) == 6U, "IMX_INS_UVW_MSG must be 6 bytes");
_Static_assert(offsetof(IMX_INS_UVW_MSG, u) == 0U, "IMX_INS_UVW_MSG.u offset");
_Static_assert(offsetof(IMX_INS_UVW_MSG, v) == 2U, "IMX_INS_UVW_MSG.v offset");
_Static_assert(offsetof(IMX_INS_UVW_MSG, w) == 4U, "IMX_INS_UVW_MSG.w offset");

/** IMX-5 WGS84 Latitude (`IMX_INS_LAT_CAN_ID = 0x10000007`, 8B LE). */
typedef struct __attribute__((packed)) {
	double lat; /**< WGS84 latitude (degrees). */
} IMX_INS_LAT_MSG;
_Static_assert(sizeof(IMX_INS_LAT_MSG) == 8U, "IMX_INS_LAT_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_INS_LAT_MSG, lat) == 0U, "IMX_INS_LAT_MSG.lat offset");

/** IMX-5 WGS84 Longitude (`IMX_INS_LON_CAN_ID = 0x10000008`, 8B LE). */
typedef struct __attribute__((packed)) {
	double lon; /**< WGS84 longitude (degrees). */
} IMX_INS_LON_MSG;
_Static_assert(sizeof(IMX_INS_LON_MSG) == 8U, "IMX_INS_LON_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_INS_LON_MSG, lon) == 0U, "IMX_INS_LON_MSG.lon offset");

/** IMX-5 WGS84 Altitude + GNSS Status (`IMX_INS_ALT_CAN_ID = 0x10000009`, 8B LE). */
typedef struct __attribute__((packed)) {
	float alt;       /**< Height above WGS84 ellipsoid (m). */
	uint32_t status; /**< `eGnssStatus`: `[7:0]` num sats, `[15:8]` fix type, `[23:16]` flags. */
} IMX_INS_ALT_MSG;
_Static_assert(sizeof(IMX_INS_ALT_MSG) == 8U, "IMX_INS_ALT_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_INS_ALT_MSG, alt) == 0U, "IMX_INS_ALT_MSG.alt offset");
_Static_assert(offsetof(IMX_INS_ALT_MSG, status) == 4U, "IMX_INS_ALT_MSG.status offset");

/** IMX-5 Mean Sea Level Altitude (`IMX_INS_MSL_CAN_ID = 0x1000000F`, 4B LE). */
typedef struct __attribute__((packed)) {
	float msl; /**< Height above mean sea level (m). */
} IMX_INS_MSL_MSG;
_Static_assert(sizeof(IMX_INS_MSL_MSG) == 4U, "IMX_INS_MSL_MSG must be 4 bytes");
_Static_assert(offsetof(IMX_INS_MSL_MSG, msl) == 0U, "IMX_INS_MSL_MSG.msl offset");

/** IMX-5 Preintegrated IMU Axis (`IMX_PREINT_PX/QY/RZ_CAN_ID = 0x10000010..0x10000012`, 6B LE). */
typedef struct __attribute__((packed)) {
	int16_t theta; /**< Delta theta (rad, `x / 1000`). */
	int16_t vel;   /**< Delta velocity (m/s, `x / 100`). */
	uint16_t dt;   /**< Integration period (s, `x / 1000`). */
} IMX_PREINT_IMU_MSG;
_Static_assert(sizeof(IMX_PREINT_IMU_MSG) == 6U, "IMX_PREINT_IMU_MSG must be 6 bytes");
_Static_assert(offsetof(IMX_PREINT_IMU_MSG, theta) == 0U, "IMX_PREINT_IMU_MSG.theta offset");
_Static_assert(offsetof(IMX_PREINT_IMU_MSG, vel) == 2U, "IMX_PREINT_IMU_MSG.vel offset");
_Static_assert(offsetof(IMX_PREINT_IMU_MSG, dt) == 4U, "IMX_PREINT_IMU_MSG.dt offset");

/** IMX-5 Dual IMU Axis (`IMX_DUAL_PX/QY/RZ_CAN_ID = 0x10000013..0x10000015`, 8B LE). */
typedef struct __attribute__((packed)) {
	int16_t theta;   /**< Angular rate (rad/s, `x / 1000`). */
	int16_t vel;     /**< Acceleration (m/s^2, `x / 100`). */
	uint32_t status; /**< IMU status (`eImuStatus`). */
} IMX_DUAL_IMU_MSG;
_Static_assert(sizeof(IMX_DUAL_IMU_MSG) == 8U, "IMX_DUAL_IMU_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_DUAL_IMU_MSG, theta) == 0U, "IMX_DUAL_IMU_MSG.theta offset");
_Static_assert(offsetof(IMX_DUAL_IMU_MSG, vel) == 2U, "IMX_DUAL_IMU_MSG.vel offset");
_Static_assert(offsetof(IMX_DUAL_IMU_MSG, status) == 4U, "IMX_DUAL_IMU_MSG.status offset");

/** IMX-5 GNSS Position Status (`IMX_GNSS1/2_POS_CAN_ID = 0x10000016..0x10000017`, 8B LE). */
typedef struct __attribute__((packed)) {
	uint32_t status;   /**< `eGnssStatus` flags. */
	uint32_t cno_mean; /**< Mean satellite CNO (dBHz). */
} IMX_GNSS_POS_STATUS_MSG;
_Static_assert(sizeof(IMX_GNSS_POS_STATUS_MSG) == 8U, "IMX_GNSS_POS_STATUS_MSG must be 8 bytes");
_Static_assert(offsetof(IMX_GNSS_POS_STATUS_MSG, status) == 0U, "IMX_GNSS_POS_STATUS_MSG.status offset");
_Static_assert(offsetof(IMX_GNSS_POS_STATUS_MSG, cno_mean) == 4U, "IMX_GNSS_POS_STATUS_MSG.cno_mean offset");

#endif /* GRCAN_MSG_DATA_H */
