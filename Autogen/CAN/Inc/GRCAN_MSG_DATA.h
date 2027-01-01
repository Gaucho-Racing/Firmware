/* Auto-generated header file */
#ifndef GRCAN_MESSAGES_H
#define GRCAN_MESSAGES_H

#include <stdint.h>

#if defined(__MINGW32__)
#define GRCAN_PACKED __attribute__((packed, gcc_struct))
#else
#define GRCAN_PACKED __attribute__((packed))
#endif

/** Ping */
typedef struct GRCAN_PACKED {
	/** Time in millis (Byte 0) */
	uint32_t timestamp;
} GRCAN_PING_MSG;
_Static_assert(sizeof(GRCAN_PING_MSG) == 4, "GRCAN_PING_MSG must match its 4-byte frame");

/** ECU Status 1 */
typedef struct GRCAN_PACKED {
	/** [Byte 0 / Bits 0-7] ECU state machine data 0: GLV Off State 1: GLV On State 2: Precharge Engaged State 3: Precharge Complete State 4: Drive Active State 5: TS Discharge State 6-7: Reserved
	 * See diagram in StateMachine.h (Byte 0) */
	uint8_t ecu_state;
	/** [Byte 1 / Bits 8-15] ECU ping targets 8: ACU (1: OK, 0: Timeout) 9: GR Inv (1: OK, 0: Timeout) 10: Fan Ctrl 1 (1: OK, 0: Timeout) 11: Fan Ctrl 2 (1: OK, 0: Timeout) 12: Fan Ctrl 3 (1: OK,
	 * 0: Timeout) 13: Dash Panel (1: OK, 0: Timeout) 14: TCM (1: OK, 0: Timeout) 15: DGPS (1: OK, 0: Timeout) (Byte 1) */
	uint8_t ping_group_1;
	/** [Byte 2 / Bits 16-23] ECU ping targets 16: Suspension FL (1: OK, 0: Timeout) 17: Suspension FR (1: OK, 0: Timeout) 18: Suspension RL (1: OK, 0: Timeout) 19: Suspension RR (1: OK, 0:
	 * Timeout) 20: InboardFloor FL (1: OK, 0: Timeout) 21: InboardFloor FR (1: OK, 0: Timeout) 22: InboardFloor RL (1: OK, 0: Timeout) 23: InboardFloor RR (1: OK, 0: Timeout) (Byte 2) */
	uint8_t ping_group_2;
	/** [Byte 3 / Bits 24-31] ECU ping targets 24: TireTemp FL (1: OK, 0: Timeout) 25: TireTemp FR (1: OK, 0: Timeout) 26: TireTemp RL (1: OK, 0: Timeout) 27: TireTemp RR (1: OK, 0: Timeout) 28:
	 * BrakeTemp FL (1: OK, 0: Timeout) 29: BrakeTemp FR (1: OK, 0: Timeout) 30: BrakeTemp RL (1: OK, 0: Timeout) 31: BrakeTemp RR (1: OK, 0: Timeout) (Byte 3) */
	uint8_t ping_group_3;
	/** Determines the forward current based on a mapping (0 = 50A, 1 = 100A, 2 = 200A, 3 = 300A, 4 = 325A, >4 invalid) (Bits 32-35) */
	unsigned int forward_ac_i_code : 4;
	/** Determines the regen current based on a mapping (0 = 0A, 1 = 15A, 2 = 30A, 3 = 45A, 4 = 60A, 5 = 75A, 6 = 90A, 7 = 105A, 8 = 120A, >8 invalid) (Bits 36-39) */
	unsigned int regen_ac_i_code : 4;
	/** the Temp of the hottest cell of the accumulator (Byte 5) */
	uint8_t max_cell_temp;
	/** % charged of the Accumulator (Byte 6) */
	uint8_t accumulator_state_of_chg;
	/** % charged of the Low Voltage Bat (Byte 7) */
	uint8_t glv_state_of_chg;
} GRCAN_ECU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_1_MSG) == 8, "GRCAN_ECU_STATUS_1_MSG must match its 8-byte frame");

/** ECU Status 2 */
typedef struct GRCAN_PACKED {
	/** Output terminal voltage of accumulator (Byte 0) */
	uint16_t tractive_system_voltage;
	/** Absolute value of speed (Byte 2) */
	uint16_t vehicle_speed;
	/** FL Wheel RPM (Byte 4) */
	uint16_t fl_wheel_rpm;
	/** FR Wheel RPM (Byte 6) */
	uint16_t fr_wheel_rpm;
} GRCAN_ECU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_2_MSG) == 8, "GRCAN_ECU_STATUS_2_MSG must match its 8-byte frame");

/** ECU Status 3 */
typedef struct GRCAN_PACKED {
	/** RL Wheel RPM (Byte 0) */
	uint16_t rl_wheel_rpm;
	/** RR Wheel RPM (Byte 2) */
	uint16_t rr_wheel_rpm;
	/** [Byte 4 / Bits 32-39] 0: BMS OK 1: IMD OK 2: BSPD OK 3: Software OK 4-7: Reserved (Byte 4) */
	uint8_t relay_states;
} GRCAN_ECU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_3_MSG) == 5, "GRCAN_ECU_STATUS_3_MSG must match its 5-byte frame");

/** ACU Status 1 */
typedef struct GRCAN_PACKED {
	/** All cell voltages added up (Byte 0) */
	uint16_t accumulator_voltage;
	/** Output terminal voltage of accumulator (Byte 2) */
	uint16_t ts_voltage;
	/** Current output of accumulator (Byte 4) */
	uint16_t accumulator_current;
	/** Accumulator state of Chg (Based on lowest cell) (Byte 6) */
	uint8_t accumulator_soc;
	/** GLV state of Chg (Byte 7) */
	uint8_t glv_soc;
} GRCAN_ACU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_1_MSG) == 8, "GRCAN_ACU_STATUS_1_MSG must match its 8-byte frame");

/** ACU Status 2 */
typedef struct GRCAN_PACKED {
	/** 20v GLV voltage (Byte 0) */
	uint8_t _20v_voltage;
	/** 12v supply voltage (Byte 1) */
	uint8_t _12v_voltage;
	/** Voltage before ACU Latch (Byte 2) */
	uint8_t sdc_voltage;
	/** Lowest cell voltage in accumulator (Byte 3) */
	uint8_t min_cell_voltage;
	/** Hottest cell in accumulator (Byte 4) */
	uint8_t max_cell_temp;
	/** [Byte 5 / Bits 40-47] 40: Over Temp (>60C) 41: Over Voltage (>4.2V/cell) 42: Under Volt (<2.5V/cell) 43: Over Current (Discharge) 44: Under Current (Chg) 45: 20V GLV Warning 46: 12V Supply
	 * Warning 47: SDC Warning (Byte 5) */
	uint8_t status_flags;
	/** [Byte 6 / Bits 48-55] 55: Precharge Timeout 54: IR- / Precharge State (0:Open, 1:Closed) 53: IR+ State (0:Open, 1:Closed) 52: Software Latch (0:Open, 1:Closed) 48-51: Reserved (Byte 6) */
	uint8_t precharge_latch_flags;
} GRCAN_ACU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_2_MSG) == 7, "GRCAN_ACU_STATUS_2_MSG must match its 7-byte frame");

/** ACU Status 3 */
typedef struct GRCAN_PACKED {
	/** 600v input voltage (Byte 0) */
	uint16_t hv_input_voltage;
	/** 20v output voltage (Byte 2) */
	uint16_t hv_output_voltage;
	/** 600v input current (Byte 4) */
	uint16_t hv_input_current;
	/** 20v output current (Byte 6) */
	uint16_t hv_output_current;
} GRCAN_ACU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_3_MSG) == 8, "GRCAN_ACU_STATUS_3_MSG must match its 8-byte frame");

/** ACU Precharge */
typedef struct GRCAN_PACKED {
	/** 0: shutdown, 1: go TS Active/Precharge (Byte 0) */
	uint8_t set_ts_active;
} GRCAN_ACU_PRECHARGE_MSG;
_Static_assert(sizeof(GRCAN_ACU_PRECHARGE_MSG) == 1, "GRCAN_ACU_PRECHARGE_MSG must match its 1-byte frame");

/** ACU Config Chg Params */
typedef struct GRCAN_PACKED {
	/** Sets the Target Charging voltage (Byte 0) */
	uint16_t chg_voltage;
	/** Sets the Target Charging Current (Byte 2) */
	uint16_t chg_current;
} GRCAN_ACU_CONFIG_CHG_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_CHG_PARAMS_MSG) == 4, "GRCAN_ACU_CONFIG_CHG_PARAMS_MSG must match its 4-byte frame");

/** ACU Config Op Params */
typedef struct GRCAN_PACKED {
	/** Sets the threshold for Minimum Cell Voltage before Shutdown (Byte 0) */
	uint8_t minimium_cell_voltage;
	/** Sets the threshold for Max Cell Temp before Shutdown (Byte 1) */
	uint8_t max_cell_temp;
} GRCAN_ACU_CONFIG_OP_PARAMS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_OP_PARAMS_MSG) == 2, "GRCAN_ACU_CONFIG_OP_PARAMS_MSG must match its 2-byte frame");

/** ACU Cell Data 1 */
typedef struct GRCAN_PACKED {
	struct {
		uint8_t voltage;
		uint8_t temperature;
	} cells[32];
} GRCAN_ACU_CELL_DATA_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_1_MSG) == 64, "GRCAN_ACU_CELL_DATA_1_MSG must match its 64-byte frame");

/** ACU Cell Data 2 */
typedef struct GRCAN_PACKED {
	struct {
		uint8_t voltage;
		uint8_t temperature;
	} cells[32];
} GRCAN_ACU_CELL_DATA_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_2_MSG) == 64, "GRCAN_ACU_CELL_DATA_2_MSG must match its 64-byte frame");

/** ACU Cell Data 3 */
typedef struct GRCAN_PACKED {
	struct {
		uint8_t voltage;
		uint8_t temperature;
	} cells[32];
} GRCAN_ACU_CELL_DATA_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_3_MSG) == 64, "GRCAN_ACU_CELL_DATA_3_MSG must match its 64-byte frame");

/** ACU Cell Data 4 */
typedef struct GRCAN_PACKED {
	struct {
		uint8_t voltage;
		uint8_t temperature;
	} cells[32];
} GRCAN_ACU_CELL_DATA_4_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_4_MSG) == 64, "GRCAN_ACU_CELL_DATA_4_MSG must match its 64-byte frame");

/** ACU Cell Data 5 */
typedef struct GRCAN_PACKED {
	struct {
		uint8_t voltage;
		uint8_t temperature;
	} cells[32];
} GRCAN_ACU_CELL_DATA_5_MSG;
_Static_assert(sizeof(GRCAN_ACU_CELL_DATA_5_MSG) == 64, "GRCAN_ACU_CELL_DATA_5_MSG must match its 64-byte frame");

/** DC DC Status */
typedef struct GRCAN_PACKED {
	/** ~20v for LV (LV only. Send 0 for HV) (Byte 0) */
	uint16_t input_voltage;
	/** ~12v for LV and ~20v for HV (Byte 2) */
	uint16_t output_voltage;
	/** Input current (LV only. Send 0 for HV) (Byte 4) */
	uint8_t input_current;
	/** Output current (Byte 5) */
	uint8_t output_current;
	/** Temp of DC-DC converter (Byte 6) */
	uint8_t dc_dc_temp;
} GRCAN_DC_DC_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DC_DC_STATUS_MSG) == 7, "GRCAN_DC_DC_STATUS_MSG must match its 7-byte frame");

/** Inv Status 1 */
typedef struct GRCAN_PACKED {
	/** 0.01 * current, int16_t (Byte 0) */
	uint16_t ac_current;
	/** 0.01 * current, int16_t (Byte 2) */
	uint16_t dc_current;
	/** RPM, int16_t (Byte 4) */
	uint16_t motor_rpm;
} GRCAN_INV_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_INV_STATUS_1_MSG) == 6, "GRCAN_INV_STATUS_1_MSG must match its 6-byte frame");

/** Inv Status 2 */
typedef struct GRCAN_PACKED {
	/** Celsius + 40, uint8_t (Byte 0) */
	uint16_t u_mosfet_temp;
	/** Celsius + 40, uint8_t (Byte 2) */
	uint16_t v_mosfet_temp;
	/** Celsius + 40, uint8_t (Byte 4) */
	uint16_t w_mosfet_temp;
} GRCAN_INV_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_INV_STATUS_2_MSG) == 6, "GRCAN_INV_STATUS_2_MSG must match its 6-byte frame");

/** Inv Status 3 */
typedef struct GRCAN_PACKED {
	/** Celsius + 40, uint8_t (Byte 0) */
	uint8_t motor_temp;
	/** TS above set max voltage, TS below set min voltage, Inv over set max temp, Motor over set max temp, Mosfet or mosfet drive error, Encoder communication or calc error, CAN message error or
	 * timeout (Byte 1) */
	uint8_t fault_bits;
	/** Reserved (Byte 2) */
	uint8_t reserved;
} GRCAN_INV_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_INV_STATUS_3_MSG) == 3, "GRCAN_INV_STATUS_3_MSG must match its 3-byte frame");

/** Inv Config */
typedef struct GRCAN_PACKED {
	/** Max AC Current (Byte 0) */
	uint16_t max_ac_current;
	/** Max DC Current (Byte 2) */
	uint16_t max_dc_current;
	/** 0: No limit      n :limited at n RPM (Byte 4) */
	uint16_t absolute_max_rpm_limit;
	/** Write 1 inverts direction (Byte 6) */
	uint8_t motor_direction;
} GRCAN_INV_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_INV_CONFIG_MSG) == 7, "GRCAN_INV_CONFIG_MSG must match its 7-byte frame");

/** Inv Cmd */
typedef struct GRCAN_PACKED {
	/** Commanded AC Current (Byte 0) */
	uint16_t set_ac_current;
	/** Commanded DC Current (Byte 2) */
	uint16_t set_dc_current;
	/** 0: No limit      n :limited at n RPM (Byte 4) */
	uint16_t rpm_limit;
	/** Field weakening strength (Byte 6) */
	uint8_t field_weakening;
	/** Write this to 1 every 100ms to enable Inv (Byte 7) */
	uint8_t drive_enable;
} GRCAN_INV_CMD_MSG;
_Static_assert(sizeof(GRCAN_INV_CMD_MSG) == 8, "GRCAN_INV_CMD_MSG must match its 8-byte frame");

/** Fan Status */
typedef struct GRCAN_PACKED {
	/** Fan RPM (Byte 0) */
	uint16_t fan_speed;
	/** 0-22 (Byte 2) */
	uint8_t input_voltage;
	/** 0-10 (Byte 3) */
	uint8_t input_current;
} GRCAN_FAN_STATUS_MSG;
_Static_assert(sizeof(GRCAN_FAN_STATUS_MSG) == 4, "GRCAN_FAN_STATUS_MSG must match its 4-byte frame");

/** Fan Cmd */
typedef struct GRCAN_PACKED {
	/** 0-100 Percent (Byte 0) */
	uint8_t fan_cmd;
} GRCAN_FAN_CMD_MSG;
_Static_assert(sizeof(GRCAN_FAN_CMD_MSG) == 1, "GRCAN_FAN_CMD_MSG must match its 1-byte frame");

/** Dash Status */
typedef struct GRCAN_PACKED {
	/** [Byte 0 / Bits 0-7] 0-3: Reserved 4: RTD Off 5: TS Off 6: RTD On 7: TS On (Byte 0) */
	uint8_t button_flags;
	/** [Byte 1 / Bits 8-15] 0-5: Reserved 6: IMD 7: BMS (Byte 1) */
	uint8_t led_flags;
} GRCAN_DASH_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DASH_STATUS_MSG) == 2, "GRCAN_DASH_STATUS_MSG must match its 2-byte frame");

/** Dash Config */
typedef struct GRCAN_PACKED {
	/** [Byte 0 / Bits 0-7] 0: BSPD led 1: IMD led 2: BMS led 3: BSPD latch 4: IMD latch 5: BMS latch 6-7: Reserved (Byte 0) */
	uint8_t led_latch_flags;
} GRCAN_DASH_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_DASH_CONFIG_MSG) == 1, "GRCAN_DASH_CONFIG_MSG must match its 1-byte frame");

/** ECU Pinging RTT */
typedef struct GRCAN_PACKED {
	/** Round trip time (Byte 0) */
	uint8_t acu_rtt;
	/** Round trip time (Byte 1) */
	uint8_t gr_inv_rtt;
	/** Round trip time (Byte 2) */
	uint8_t fan_ctrl_1_rtt;
	/** Round trip time (Byte 3) */
	uint8_t fan_ctrl_2_rtt;
	/** Round trip time (Byte 4) */
	uint8_t fan_ctrl_3_rtt;
	/** Round trip time (Byte 5) */
	uint8_t dash_panel_rtt;
	/** Round trip time (Byte 6) */
	uint8_t tcm_rtt;
	/** Round trip time (Byte 7) */
	uint8_t tire_temp_fl_rtt;
	/** Round trip time (Byte 8) */
	uint8_t tire_temp_fr_rtt;
	/** Round trip time (Byte 9) */
	uint8_t tire_temp_rl_rtt;
	/** Round trip time (Byte 10) */
	uint8_t tire_temp_rr_rtt;
	/** Round trip time (Byte 11) */
	uint8_t suspension_node_fl_rtt;
	/** Round trip time (Byte 12) */
	uint8_t suspension_node_fr_rtt;
	/** Round trip time (Byte 13) */
	uint8_t suspension_node_rl_rtt;
	/** Round trip time (Byte 14) */
	uint8_t suspension_node_rr_rtt;
	/** Round trip time (Byte 15) */
	uint8_t inboard_floor_fl_rtt;
	/** Round trip time (Byte 16) */
	uint8_t inboard_floor_fr_rtt;
	/** Round trip time (Byte 17) */
	uint8_t inboard_floor_rl_rtt;
	/** Round trip time (Byte 18) */
	uint8_t inboard_floor_rr_rtt;
	/** Round trip time (Byte 19) */
	uint8_t brake_temp_fl_rtt;
	/** Round trip time (Byte 20) */
	uint8_t brake_temp_fr_rtt;
	/** Round trip time (Byte 21) */
	uint8_t brake_temp_rl_rtt;
	/** Round trip time (Byte 22) */
	uint8_t brake_temp_rr_rtt;
	/** Round trip time (Byte 23) */
	uint8_t dgps_rtt;
} GRCAN_ECU_PINGING_RTT_MSG;
_Static_assert(sizeof(GRCAN_ECU_PINGING_RTT_MSG) == 24, "GRCAN_ECU_PINGING_RTT_MSG must match its 24-byte frame");

/** ECU Analog Data */
typedef struct GRCAN_PACKED {
	/** 4-20 mA signal (Byte 0) */
	uint16_t bspd_signal;
	/** 4-20 mA signal (Byte 2) */
	uint16_t bse_signal;
	/** 4-20 mA signal (Byte 4) */
	uint16_t apps_1_signal;
	/** 4-20 mA signal (Byte 6) */
	uint16_t apps_2_signal;
	/** 4-20 mA signal (Byte 8) */
	uint16_t brakeline_f_signal;
	/** 4-20 mA signal (Byte 10) */
	uint16_t brakeline_r_signal;
	/** 4-20 mA signal (Byte 12) */
	uint16_t steering_angle_signal;
	/** 4-20 mA signal (Byte 14) */
	uint16_t aux_signal;
	/** 0-100% percentage (Byte 16) */
	uint16_t acc_pedal_travel;
	/** Pressure (Byte 18) */
	uint16_t brake_pedal_pressure;
} GRCAN_ECU_ANALOG_DATA_MSG;
_Static_assert(sizeof(GRCAN_ECU_ANALOG_DATA_MSG) == 20, "GRCAN_ECU_ANALOG_DATA_MSG must match its 20-byte frame");

/** ECU Config */
typedef struct GRCAN_PACKED {
	/** Delay for which to consider pings timed out (Byte 0) */
	uint8_t ping_timeout_delay;
	/** Minimum brake f psi for which to consider the brakes pressed (Byte 1) */
	uint8_t brake_f_min;
	/** Minimum brake r psi for which to consider the brakes pressed (Byte 2) */
	uint8_t brake_r_min;
	/** Minimum brake bse psi for which to consider the brakes pressed (Byte 3) */
	uint8_t brake_bse_min;
	/** Minimum value that the APPS 1 sensor is expected to read (Byte 4) */
	uint8_t apps_1_min;
	/** Minimum value that the APPS 2 sensor is expected to read (Byte 5) */
	uint8_t apps_2_min;
	/** Maximum value that the APPS 1 sensor is expected to read (Byte 6) */
	uint8_t apps_1_max;
	/** Maximum value that the APPS 2 sensor is expected to read (Byte 7) */
	uint8_t apps_2_max;
	/** Percentage deadzone of the APPS for which to not consider the pedals to have traveled (Byte 8) */
	uint8_t apps_deadzone;
	/** Minimum acceptable BMS sense value such that the BMS is not considered in failure (Byte 9) */
	uint8_t bms_min_threshold;
	/** Maximum acceptable BMS sense value such that the BMS is not considered in failure (Byte 10) */
	uint8_t bms_max_threshold;
	/** Minimum acceptable IMD sense value such that the BMS is not considered in failure (Byte 11) */
	uint8_t imd_min_threshold;
	/** Maximum acceptable IMD sense value such that the BMS is not considered in failure (Byte 12) */
	uint8_t imd_max_threshold;
	/** Minimum acceptable BSPD sense value such that the BMS is not considered in failure (Byte 13) */
	uint8_t bspd_min_threshold;
	/** Maximum acceptable BSPD sense value such that the BMS is not considered in failure (Byte 14) */
	uint8_t bspd_max_threshold;
	/** Maximum acceptable time to remain precharging before discharging (Byte 15) */
	uint8_t max_precharge_time;
	/** TBD (Byte 16) */
	uint8_t regen_strength;
	/** Enable or disable regenerative braking (Byte 17) */
	uint8_t enable_regen;
	/** Reserved (Byte 18) */
	uint16_t reserved;
} GRCAN_ECU_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_ECU_CONFIG_MSG) == 20, "GRCAN_ECU_CONFIG_MSG must match its 20-byte frame");

/** UVW DGPS */
typedef struct GRCAN_PACKED {
	/** U (Byte 0) */
	uint16_t dgps_u;
	/** V (Byte 2) */
	uint16_t dgps_v;
	/** W (Byte 4) */
	uint16_t dgps_w;
} GRCAN_UVW_DGPS_MSG;
_Static_assert(sizeof(GRCAN_UVW_DGPS_MSG) == 6, "GRCAN_UVW_DGPS_MSG must match its 6-byte frame");

/** GPS LAT */
typedef struct GRCAN_PACKED {
	/** lattitude (Byte 0) */
	uint64_t lat;
} GRCAN_GPS_LAT_MSG;
_Static_assert(sizeof(GRCAN_GPS_LAT_MSG) == 8, "GRCAN_GPS_LAT_MSG must match its 8-byte frame");

/** GPS LON */
typedef struct GRCAN_PACKED {
	/** longitude (Byte 0) */
	uint64_t lon;
} GRCAN_GPS_LON_MSG;
_Static_assert(sizeof(GRCAN_GPS_LON_MSG) == 8, "GRCAN_GPS_LON_MSG must match its 8-byte frame");

/** GPS ALT */
typedef struct GRCAN_PACKED {
	/** altitude (Byte 0) */
	uint64_t alt;
} GRCAN_GPS_ALT_MSG;
_Static_assert(sizeof(GRCAN_GPS_ALT_MSG) == 8, "GRCAN_GPS_ALT_MSG must match its 8-byte frame");

/** GPS PX */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint16_t theta;
	/** Byte 2 (Byte 2) */
	uint16_t acc;
	/** Byte 4 (Byte 4) */
	uint32_t status;
} GRCAN_GPS_PX_MSG;
_Static_assert(sizeof(GRCAN_GPS_PX_MSG) == 8, "GRCAN_GPS_PX_MSG must match its 8-byte frame");

/** GPS QY */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint16_t theta;
	/** Byte 2 (Byte 2) */
	uint16_t acc;
	/** Byte 4 (Byte 4) */
	uint32_t status;
} GRCAN_GPS_QY_MSG;
_Static_assert(sizeof(GRCAN_GPS_QY_MSG) == 8, "GRCAN_GPS_QY_MSG must match its 8-byte frame");

/** GPS RZ */
typedef struct GRCAN_PACKED {
	/** Byte 0 (Byte 0) */
	uint16_t theta;
	/** Byte 2 (Byte 2) */
	uint16_t acc;
	/** Byte 4 (Byte 4) */
	uint32_t status;
} GRCAN_GPS_RZ_MSG;
_Static_assert(sizeof(GRCAN_GPS_RZ_MSG) == 8, "GRCAN_GPS_RZ_MSG must match its 8-byte frame");

/** Tire Temp Frame 0 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 0 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 0 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 0 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 0 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 0 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 0 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 0 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 0 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 0 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 0 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 0 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 0 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 0 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 0 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 0 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 0 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 0 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 0 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 0 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 0 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 0 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 0 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 0 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 0 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 0 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 0 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 0 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 0 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 0 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 0 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 0 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 0 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_0_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_0_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_0_MSG must match its 64-byte frame");

/** Tire Temp Frame 1 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 1 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 1 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 1 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 1 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 1 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 1 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 1 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 1 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 1 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 1 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 1 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 1 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 1 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 1 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 1 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 1 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 1 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 1 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 1 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 1 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 1 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 1 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 1 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 1 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 1 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 1 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 1 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 1 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 1 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 1 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 1 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 1 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_1_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_1_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_1_MSG must match its 64-byte frame");

/** Tire Temp Frame 2 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 2 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 2 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 2 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 2 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 2 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 2 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 2 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 2 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 2 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 2 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 2 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 2 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 2 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 2 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 2 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 2 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 2 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 2 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 2 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 2 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 2 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 2 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 2 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 2 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 2 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 2 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 2 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 2 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 2 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 2 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 2 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 2 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_2_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_2_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_2_MSG must match its 64-byte frame");

/** Tire Temp Frame 3 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 3 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 3 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 3 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 3 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 3 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 3 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 3 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 3 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 3 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 3 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 3 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 3 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 3 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 3 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 3 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 3 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 3 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 3 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 3 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 3 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 3 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 3 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 3 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 3 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 3 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 3 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 3 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 3 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 3 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 3 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 3 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 3 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_3_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_3_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_3_MSG must match its 64-byte frame");

/** Tire Temp Frame 4 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 4 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 4 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 4 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 4 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 4 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 4 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 4 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 4 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 4 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 4 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 4 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 4 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 4 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 4 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 4 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 4 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 4 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 4 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 4 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 4 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 4 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 4 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 4 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 4 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 4 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 4 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 4 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 4 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 4 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 4 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 4 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 4 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_4_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_4_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_4_MSG must match its 64-byte frame");

/** Tire Temp Frame 5 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 5 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 5 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 5 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 5 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 5 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 5 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 5 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 5 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 5 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 5 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 5 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 5 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 5 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 5 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 5 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 5 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 5 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 5 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 5 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 5 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 5 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 5 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 5 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 5 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 5 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 5 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 5 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 5 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 5 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 5 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 5 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 5 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_5_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_5_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_5_MSG must match its 64-byte frame");

/** Tire Temp Frame 6 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 6 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 6 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 6 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 6 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 6 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 6 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 6 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 6 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 6 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 6 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 6 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 6 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 6 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 6 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 6 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 6 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 6 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 6 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 6 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 6 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 6 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 6 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 6 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 6 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 6 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 6 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 6 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 6 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 6 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 6 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 6 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 6 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_6_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_6_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_6_MSG must match its 64-byte frame");

/** Tire Temp Frame 7 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 7 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 7 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 7 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 7 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 7 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 7 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 7 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 7 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 7 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 7 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 7 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 7 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 7 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 7 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 7 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 7 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 7 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 7 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 7 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 7 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 7 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 7 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 7 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 7 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 7 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 7 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 7 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 7 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 7 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 7 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 7 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 7 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_7_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_7_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_7_MSG must match its 64-byte frame");

/** Tire Temp Frame 8 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 8 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 8 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 8 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 8 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 8 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 8 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 8 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 8 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 8 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 8 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 8 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 8 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 8 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 8 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 8 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 8 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 8 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 8 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 8 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 8 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 8 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 8 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 8 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 8 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 8 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 8 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 8 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 8 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 8 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 8 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 8 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 8 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_8_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_8_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_8_MSG must match its 64-byte frame");

/** Tire Temp Frame 9 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 9 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 9 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 9 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 9 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 9 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 9 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 9 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 9 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 9 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 9 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 9 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 9 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 9 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 9 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 9 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 9 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 9 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 9 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 9 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 9 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 9 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 9 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 9 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 9 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 9 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 9 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 9 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 9 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 9 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 9 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 9 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 9 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_9_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_9_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_9_MSG must match its 64-byte frame");

/** Tire Temp Frame 10 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 10 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 10 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 10 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 10 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 10 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 10 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 10 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 10 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 10 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 10 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 10 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 10 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 10 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 10 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 10 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 10 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 10 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 10 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 10 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 10 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 10 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 10 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 10 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 10 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 10 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 10 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 10 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 10 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 10 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 10 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 10 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 10 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_10_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_10_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_10_MSG must match its 64-byte frame");

/** Tire Temp Frame 11 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 11 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 11 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 11 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 11 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 11 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 11 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 11 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 11 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 11 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 11 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 11 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 11 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 11 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 11 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 11 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 11 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 11 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 11 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 11 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 11 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 11 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 11 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 11 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 11 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 11 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 11 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 11 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 11 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 11 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 11 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 11 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 11 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_11_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_11_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_11_MSG must match its 64-byte frame");

/** Tire Temp Frame 12 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 12 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 12 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 12 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 12 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 12 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 12 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 12 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 12 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 12 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 12 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 12 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 12 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 12 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 12 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 12 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 12 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 12 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 12 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 12 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 12 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 12 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 12 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 12 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 12 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 12 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 12 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 12 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 12 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 12 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 12 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 12 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 12 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_12_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_12_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_12_MSG must match its 64-byte frame");

/** Tire Temp Frame 13 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 13 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 13 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 13 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 13 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 13 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 13 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 13 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 13 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 13 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 13 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 13 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 13 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 13 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 13 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 13 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 13 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 13 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 13 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 13 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 13 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 13 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 13 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 13 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 13 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 13 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 13 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 13 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 13 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 13 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 13 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 13 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 13 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_13_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_13_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_13_MSG must match its 64-byte frame");

/** Tire Temp Frame 14 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 14 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 14 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 14 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 14 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 14 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 14 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 14 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 14 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 14 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 14 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 14 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 14 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 14 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 14 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 14 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 14 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 14 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 14 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 14 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 14 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 14 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 14 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 14 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 14 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 14 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 14 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 14 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 14 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 14 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 14 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 14 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 14 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_14_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_14_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_14_MSG must match its 64-byte frame");

/** Tire Temp Frame 15 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 15 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 15 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 15 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 15 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 15 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 15 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 15 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 15 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 15 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 15 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 15 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 15 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 15 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 15 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 15 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 15 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 15 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 15 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 15 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 15 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 15 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 15 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 15 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 15 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 15 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 15 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 15 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 15 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 15 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 15 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 15 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 15 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_15_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_15_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_15_MSG must match its 64-byte frame");

/** Tire Temp Frame 16 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 16 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 16 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 16 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 16 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 16 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 16 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 16 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 16 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 16 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 16 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 16 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 16 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 16 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 16 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 16 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 16 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 16 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 16 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 16 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 16 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 16 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 16 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 16 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 16 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 16 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 16 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 16 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 16 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 16 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 16 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 16 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 16 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_16_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_16_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_16_MSG must match its 64-byte frame");

/** Tire Temp Frame 17 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 17 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 17 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 17 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 17 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 17 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 17 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 17 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 17 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 17 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 17 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 17 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 17 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 17 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 17 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 17 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 17 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 17 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 17 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 17 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 17 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 17 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 17 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 17 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 17 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 17 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 17 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 17 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 17 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 17 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 17 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 17 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 17 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_17_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_17_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_17_MSG must match its 64-byte frame");

/** Tire Temp Frame 18 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 18 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 18 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 18 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 18 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 18 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 18 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 18 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 18 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 18 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 18 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 18 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 18 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 18 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 18 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 18 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 18 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 18 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 18 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 18 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 18 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 18 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 18 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 18 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 18 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 18 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 18 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 18 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 18 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 18 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 18 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 18 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 18 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_18_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_18_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_18_MSG must match its 64-byte frame");

/** Tire Temp Frame 19 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 19 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 19 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 19 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 19 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 19 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 19 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 19 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 19 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 19 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 19 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 19 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 19 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 19 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 19 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 19 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 19 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 19 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 19 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 19 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 19 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 19 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 19 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 19 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 19 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 19 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 19 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 19 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 19 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 19 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 19 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 19 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 19 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_19_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_19_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_19_MSG must match its 64-byte frame");

/** Tire Temp Frame 20 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 20 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 20 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 20 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 20 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 20 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 20 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 20 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 20 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 20 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 20 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 20 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 20 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 20 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 20 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 20 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 20 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 20 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 20 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 20 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 20 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 20 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 20 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 20 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 20 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 20 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 20 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 20 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 20 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 20 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 20 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 20 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 20 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_20_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_20_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_20_MSG must match its 64-byte frame");

/** Tire Temp Frame 21 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 21 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 21 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 21 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 21 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 21 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 21 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 21 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 21 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 21 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 21 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 21 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 21 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 21 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 21 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 21 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 21 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 21 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 21 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 21 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 21 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 21 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 21 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 21 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 21 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 21 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 21 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 21 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 21 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 21 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 21 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 21 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 21 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_21_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_21_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_21_MSG must match its 64-byte frame");

/** Tire Temp Frame 22 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 22 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 22 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 22 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 22 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 22 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 22 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 22 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 22 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 22 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 22 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 22 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 22 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 22 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 22 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 22 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 22 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 22 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 22 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 22 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 22 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 22 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 22 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 22 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 22 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 22 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 22 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 22 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 22 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 22 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 22 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 22 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 22 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_22_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_22_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_22_MSG must match its 64-byte frame");

/** Tire Temp Frame 23 */
typedef struct GRCAN_PACKED {
	/** Tire Temp frame 23 pixel 0 (Byte 0) */
	uint16_t pixel0;
	/** Tire Temp frame 23 pixel 1 (Byte 2) */
	uint16_t pixel1;
	/** Tire Temp frame 23 pixel 2 (Byte 4) */
	uint16_t pixel2;
	/** Tire Temp frame 23 pixel 3 (Byte 6) */
	uint16_t pixel3;
	/** Tire Temp frame 23 pixel 4 (Byte 8) */
	uint16_t pixel4;
	/** Tire Temp frame 23 pixel 5 (Byte 10) */
	uint16_t pixel5;
	/** Tire Temp frame 23 pixel 6 (Byte 12) */
	uint16_t pixel6;
	/** Tire Temp frame 23 pixel 7 (Byte 14) */
	uint16_t pixel7;
	/** Tire Temp frame 23 pixel 8 (Byte 16) */
	uint16_t pixel8;
	/** Tire Temp frame 23 pixel 9 (Byte 18) */
	uint16_t pixel9;
	/** Tire Temp frame 23 pixel 10 (Byte 20) */
	uint16_t pixel10;
	/** Tire Temp frame 23 pixel 11 (Byte 22) */
	uint16_t pixel11;
	/** Tire Temp frame 23 pixel 12 (Byte 24) */
	uint16_t pixel12;
	/** Tire Temp frame 23 pixel 13 (Byte 26) */
	uint16_t pixel13;
	/** Tire Temp frame 23 pixel 14 (Byte 28) */
	uint16_t pixel14;
	/** Tire Temp frame 23 pixel 15 (Byte 30) */
	uint16_t pixel15;
	/** Tire Temp frame 23 pixel 16 (Byte 32) */
	uint16_t pixel16;
	/** Tire Temp frame 23 pixel 17 (Byte 34) */
	uint16_t pixel17;
	/** Tire Temp frame 23 pixel 18 (Byte 36) */
	uint16_t pixel18;
	/** Tire Temp frame 23 pixel 19 (Byte 38) */
	uint16_t pixel19;
	/** Tire Temp frame 23 pixel 20 (Byte 40) */
	uint16_t pixel20;
	/** Tire Temp frame 23 pixel 21 (Byte 42) */
	uint16_t pixel21;
	/** Tire Temp frame 23 pixel 22 (Byte 44) */
	uint16_t pixel22;
	/** Tire Temp frame 23 pixel 23 (Byte 46) */
	uint16_t pixel23;
	/** Tire Temp frame 23 pixel 24 (Byte 48) */
	uint16_t pixel24;
	/** Tire Temp frame 23 pixel 25 (Byte 50) */
	uint16_t pixel25;
	/** Tire Temp frame 23 pixel 26 (Byte 52) */
	uint16_t pixel26;
	/** Tire Temp frame 23 pixel 27 (Byte 54) */
	uint16_t pixel27;
	/** Tire Temp frame 23 pixel 28 (Byte 56) */
	uint16_t pixel28;
	/** Tire Temp frame 23 pixel 29 (Byte 58) */
	uint16_t pixel29;
	/** Tire Temp frame 23 pixel 30 (Byte 60) */
	uint16_t pixel30;
	/** Tire Temp frame 23 pixel 31 (Byte 62) */
	uint16_t pixel31;
} GRCAN_TIRE_TEMP_FRAME_23_MSG;
_Static_assert(sizeof(GRCAN_TIRE_TEMP_FRAME_23_MSG) == 64, "GRCAN_TIRE_TEMP_FRAME_23_MSG must match its 64-byte frame");

/** Brake Temp */
typedef struct GRCAN_PACKED {
	/** Brake rotor Temp (Byte 0) */
	uint16_t temp;
} GRCAN_BRAKE_TEMP_MSG;
_Static_assert(sizeof(GRCAN_BRAKE_TEMP_MSG) == 2, "GRCAN_BRAKE_TEMP_MSG must match its 2-byte frame");

/** Wheel Speed */
typedef struct GRCAN_PACKED {
	/** Wheel speed rpm (Byte 0) */
	uint16_t speed;
} GRCAN_WHEEL_SPEED_MSG;
_Static_assert(sizeof(GRCAN_WHEEL_SPEED_MSG) == 2, "GRCAN_WHEEL_SPEED_MSG must match its 2-byte frame");

/** Suspension IMU Mag Data */
typedef struct GRCAN_PACKED {
	/** BMI323 accelerometer X (Byte 0) */
	uint16_t bmi323_acc_x;
	/** BMI323 accelerometer Y (Byte 2) */
	uint16_t bmi323_acc_y;
	/** BMI323 accelerometer Z (Byte 4) */
	uint16_t bmi323_acc_z;
	/** BMI323 gyroscope X (Byte 6) */
	uint16_t bmi323_gyro_x;
	/** BMI323 gyroscope Y (Byte 8) */
	uint16_t bmi323_gyro_y;
	/** BMI323 gyroscope Z (Byte 10) */
	uint16_t bmi323_gyro_z;
	/** BMI323 temperature (Byte 12) */
	uint16_t bmi323_temp;
	/** BMI323 status (Byte 14) */
	uint16_t bmi323_status;
	/** Magnetic encoder temperature (Byte 16) */
	uint16_t mag_temp;
	/** The lineation of groupings for hysteresis (Byte 18) */
	uint16_t mag_hysteresis;
	/** Magnetic encoder angle (Byte 20) */
	uint16_t mag_angle;
	/** Magnetic encoder turns (Byte 22) */
	uint16_t mag_turns;
} GRCAN_SUSPENSION_IMU_MAG_DATA_MSG;
_Static_assert(sizeof(GRCAN_SUSPENSION_IMU_MAG_DATA_MSG) == 24, "GRCAN_SUSPENSION_IMU_MAG_DATA_MSG must match its 24-byte frame");

/** InboardFloor IMU ToF Data */
typedef struct GRCAN_PACKED {
	/** BMI323 accelerometer X (Byte 0) */
	uint16_t bmi323_acc_x;
	/** BMI323 accelerometer Y (Byte 2) */
	uint16_t bmi323_acc_y;
	/** BMI323 accelerometer Z (Byte 4) */
	uint16_t bmi323_acc_z;
	/** BMI323 gyroscope X (Byte 6) */
	uint16_t bmi323_gyro_x;
	/** BMI323 gyroscope Y (Byte 8) */
	uint16_t bmi323_gyro_y;
	/** BMI323 gyroscope Z (Byte 10) */
	uint16_t bmi323_gyro_z;
	/** BMI323 temperature (Byte 12) */
	uint16_t bmi323_temp;
	/** BMI323 status (Byte 14) */
	uint16_t bmi323_status;
	/** Time-of-flight range status (Byte 16) */
	uint8_t range_status;
	/** Time-of-flight distance (Byte 17) */
	uint16_t distance_mm;
	/** Time-of-flight ambient rate (Byte 19) */
	uint16_t ambient_rate_kcps;
	/** Time-of-flight ambient rate per SPAD (Byte 21) */
	uint16_t ambient_per_spad_kcps;
	/** Time-of-flight signal rate (Byte 23) */
	uint16_t signal_rate_kcps;
	/** Time-of-flight signal rate per SPAD (Byte 25) */
	uint16_t signal_per_spad_kcps;
	/** Time-of-flight SPAD count (Byte 27) */
	uint16_t number_of_spad;
	/** Time-of-flight sigma (Byte 29) */
	uint16_t sigma_mm;
	/** Reserved (Byte 31) */
	uint8_t reserved;
} GRCAN_INBOARDFLOOR_IMU_TOF_DATA_MSG;
_Static_assert(sizeof(GRCAN_INBOARDFLOOR_IMU_TOF_DATA_MSG) == 32, "GRCAN_INBOARDFLOOR_IMU_TOF_DATA_MSG must match its 32-byte frame");

/** RTD Light Ctrl */
typedef struct GRCAN_PACKED {
	/** Intensity of the red channel on the RTD button dash light ONLY when in GLV On, ignored otherwise (Byte 0) */
	uint8_t red;
	/** Intensity of the green channel on the RTD button dash light ONLY when in GLV On, ignored otherwise (Byte 1) */
	uint8_t green;
	/** Intensity of the blue channel on the RTD button dash light ONLY when in GLV On, ignored otherwise (Byte 2) */
	uint8_t blue;
} GRCAN_RTD_LIGHT_CTRL_MSG;
_Static_assert(sizeof(GRCAN_RTD_LIGHT_CTRL_MSG) == 3, "GRCAN_RTD_LIGHT_CTRL_MSG must match its 3-byte frame");

/** Regen Buttons */
typedef struct GRCAN_PACKED {
	/** [Byte 0 / Bits 0-7] bit 0 (mask 0x01) left held. Bit 1 (mask 0x02) right held. Bits 2-7 Reserved (Byte 0) */
	uint8_t button_flags;
} GRCAN_REGEN_BUTTONS_MSG;
_Static_assert(sizeof(GRCAN_REGEN_BUTTONS_MSG) == 1, "GRCAN_REGEN_BUTTONS_MSG must match its 1-byte frame");

#endif
