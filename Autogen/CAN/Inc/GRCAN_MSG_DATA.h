/* Auto-generated header file */
#ifndef GRCAN_MESSAGES_H
#define GRCAN_MESSAGES_H

#include <stdint.h>

#if defined(__MINGW32__)
#define GRCAN_PACKED __attribute__((packed, gcc_struct))
#else
#define GRCAN_PACKED __attribute__((packed))
#endif

/** ECU Status 1 */
typedef struct GRCAN_PACKED {
	/** ECU State ECU State ECU State ECU State ECU State ECU State (Byte 0) */
	uint8_t glv_off_glv_on_precharge_engaged_precharge_complete_drive_active_ts_discharge;
	/** Max inverter forward current (0-12) Max inverter regen current (Byte 1) */
	uint8_t power_level_regen_level;
	/** Percent charged of the accumulator (Byte 2) */
	uint8_t accumulator_soc;
	/** Percent charged of the low voltage battery (Byte 3) */
	uint8_t glv_soc;
	/** Absolute value of speed (Byte 4) */
	uint16_t vehicle_speed;
	/** Output terminal voltage of accumulator (Byte 6) */
	uint16_t ts_voltage;
} GRCAN_ECU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_1_MSG) == 8, "GRCAN_ECU_STATUS_1_MSG must match its 8-byte frame");

/** ECU Status 2 */
typedef struct GRCAN_PACKED {
	/** Temperature of the hottest cell of the accumulator (Byte 0) */
	uint8_t max_cell_temp;
	/** If the traction control is active or not If the launch control is active or not If the the throttle is blocked or not via BSE/APPS If the the BMS has tripped the SDC or not If the the IMD
	 * has tripped the SDC or not If the the BSPD has tripped the SDC or not If the boot-only lamp check is in progress or not If the APPS has been detected as implausible (Byte 1) */
	uint8_t traction_control_launch_control_bse_apps_violation_bms_tripped_imd_tripped_bspd_tripped_lamp_check_apps_implausibility;
	/** Rotations per minute of the FL wheel (Byte 2) */
	uint16_t front_left_wheel_rpm;
	/** Rotations per minute of the FR wheel (Byte 4) */
	uint16_t front_right_wheel_rpm;
	/** Rotations per minute of the RL wheel (Byte 6) */
	uint16_t rear_left_wheel_rpm;
} GRCAN_ECU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_2_MSG) == 8, "GRCAN_ECU_STATUS_2_MSG must match its 8-byte frame");

/** ECU Status 3 */
typedef struct GRCAN_PACKED {
	/** Rotations per minute of the RR wheel (Byte 0) */
	uint16_t rear_right_wheel_rpm;
	/** Rotations per minute of the wheel as reported by eRPM (Byte 2) */
	uint16_t inverter_rpm;
} GRCAN_ECU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ECU_STATUS_3_MSG) == 4, "GRCAN_ECU_STATUS_3_MSG must match its 4-byte frame");

/** ACU Status 1 */
typedef struct GRCAN_PACKED {
	/** All cell voltages added up (Byte 0) */
	uint16_t accumulator_voltage;
	/** Output terminal voltage of accumulator (Byte 2) */
	uint16_t ts_voltage;
	/** Current output of accumulator (Byte 4) */
	uint16_t accumulator_current;
	/** Accumulator state of charge (Based on lowest cell) (Byte 6) */
	uint8_t accumulator_soc;
	/** GLV state of charge (Byte 7) */
	uint8_t glv_soc;
} GRCAN_ACU_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_1_MSG) == 8, "GRCAN_ACU_STATUS_1_MSG must match its 8-byte frame");

/** ACU Status 2 */
typedef struct GRCAN_PACKED {
	/** 20v GLV voltage (Byte 0) */
	uint8_t _20v_voltage;
	/** 12v supply voltage (Byte 1) */
	uint8_t _12v_voltage;
	/** Voltage before ACU latch (Byte 2) */
	uint8_t sdc_voltage;
	/** Lowest cell voltage in accumulator (Byte 3) */
	uint8_t min_cell_voltage;
	/** Hottest cell in accumulator (Byte 4) */
	uint8_t max_cell_temp;
	/** Over temp (>60c) Over voltage (>4.2v per cell) Under voltage (<2.5v per cell) Over current (discharge) Under current (charging) 20v GLV too low (<15?) 12v GLV too low (<10?) SDC too low
	 * (<9?) (Byte 5) */
	uint8_t over_temp_error_over_voltage_error_under_voltage_error_over_current_error_under_current_error_under_voltage_20v_warning_under_voltage_12v_warning_under_voltage_sdc_warning;
	/** Precharge timed out 0: Open 1: Closed 0: Open 1: Closed 0: Open 1: Closed (Byte 6) */
	uint8_t precharge_error_ir_minus_precharge_state_ir_plus_state_software_latch;
} GRCAN_ACU_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_2_MSG) == 7, "GRCAN_ACU_STATUS_2_MSG must match its 7-byte frame");

/** ACU Status 3 */
typedef struct GRCAN_PACKED {
	/** 600v Input Voltage (Byte 0) */
	uint16_t hv_input_voltage;
	/** 20v Output Voltage (Byte 2) */
	uint16_t hv_output_voltage;
	/** 600v Input Current (Byte 4) */
	uint16_t hv_input_current;
	/** 20v Output Current (Byte 6) */
	uint16_t hv_output_current;
} GRCAN_ACU_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_ACU_STATUS_3_MSG) == 8, "GRCAN_ACU_STATUS_3_MSG must match its 8-byte frame");

/** ACU Precharge */
typedef struct GRCAN_PACKED {
	/** 0: shutdown, 1: go TS active/precharge (Byte 0) */
	uint8_t set_ts_active;
} GRCAN_ACU_PRECHARGE_MSG;
_Static_assert(sizeof(GRCAN_ACU_PRECHARGE_MSG) == 1, "GRCAN_ACU_PRECHARGE_MSG must match its 1-byte frame");

/** ACU Config Charge Parameters */
typedef struct GRCAN_PACKED {
	/** Sets the target charging voltage (Byte 0) */
	uint16_t charge_voltage;
	/** Sets the target charging current (Byte 2) */
	uint16_t charge_current;
} GRCAN_ACU_CONFIG_CHARGE_PARAMETERS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_CHARGE_PARAMETERS_MSG) == 4, "GRCAN_ACU_CONFIG_CHARGE_PARAMETERS_MSG must match its 4-byte frame");

/** ACU Config Operation Parameters */
typedef struct GRCAN_PACKED {
	/** Sets the threshold for minimum cell voltage before shutdown (Byte 0) */
	uint8_t minimum_cell_voltage;
	/** Sets the threshold for Max Cell Temperature before Shutdown (Byte 1) */
	uint8_t max_cell_temperature;
} GRCAN_ACU_CONFIG_OPERATION_PARAMETERS_MSG;
_Static_assert(sizeof(GRCAN_ACU_CONFIG_OPERATION_PARAMETERS_MSG) == 2, "GRCAN_ACU_CONFIG_OPERATION_PARAMETERS_MSG must match its 2-byte frame");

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

/** GR Inverter Status 1 */
typedef struct GRCAN_PACKED {
	/** AC current of the inverter output (Byte 0) */
	uint16_t ac_current;
	/** DC current of the inverter input (Byte 2) */
	uint16_t dc_current;
	/** Output motor eRPM (Byte 4) */
	uint16_t motor_rpm;
} GRCAN_GR_INVERTER_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_GR_INVERTER_STATUS_1_MSG) == 6, "GRCAN_GR_INVERTER_STATUS_1_MSG must match its 6-byte frame");

/** GR Inverter Status 2 */
typedef struct GRCAN_PACKED {
	/** Temperature of the U mosfet (Byte 0) */
	uint8_t u_temperature;
	/** Reserved (Byte 1) */
	uint8_t reserved;
	/** Temperature of the V mosfet (Byte 2) */
	uint8_t v_temperature;
	/** Reserved (Byte 3) */
	uint8_t reserved_1;
	/** Temperature of the W mosfet (Byte 4) */
	uint8_t w_temperature;
	/** Reserved (Byte 5) */
	uint8_t reserved_2;
} GRCAN_GR_INVERTER_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GR_INVERTER_STATUS_2_MSG) == 6, "GRCAN_GR_INVERTER_STATUS_2_MSG must match its 6-byte frame");

/** GR Inverter Status 3 */
typedef struct GRCAN_PACKED {
	/** Temperature of the motor (Byte 0) */
	uint8_t motor_temperature;
	/** TS above set max voltage TS below set min voltage Inverter over set max temperature Motor over set max temperature Mosfet or mosfet drive error Encoder communication or calc error CAN
	 * message error or timeout (Byte 1) */
	uint8_t over_voltage_fault_under_voltage_fault_inverter_overtemp_fault_motor_overtemp_fault_transistor_fault_encoder_fault_can_fault;
} GRCAN_GR_INVERTER_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_GR_INVERTER_STATUS_3_MSG) == 2, "GRCAN_GR_INVERTER_STATUS_3_MSG must match its 2-byte frame");

/** GR Inverter Config */
typedef struct GRCAN_PACKED {
	/** Max AC current of the inverter output (Byte 0) */
	uint16_t max_ac_current;
	/** Max DC current of the inverter output (Byte 2) */
	uint16_t max_dc_current;
	/** 0 is no limit, otherwise limited at the limit (Byte 4) */
	uint16_t absolute_max_rpm_limit;
	/** If the motor is inverted (Byte 6) */
	uint8_t motor_direction;
	/** Reserved (Byte 7) */
	uint8_t reserved;
} GRCAN_GR_INVERTER_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_GR_INVERTER_CONFIG_MSG) == 8, "GRCAN_GR_INVERTER_CONFIG_MSG must match its 8-byte frame");

/** GR Inverter Command */
typedef struct GRCAN_PACKED {
	/** Commanded AC current (Byte 0) */
	uint16_t set_ac_current;
	/** Commanded DC current (Byte 2) */
	uint16_t set_dc_current;
	/** 0 is no limit, otherwise limited at the limit (Byte 4) */
	uint16_t rpm_limit;
	/** Field weakening strength (Byte 6) */
	uint8_t field_weakening;
	/** Write this to 1 every 100ms to enable inverter (Byte 7) */
	uint8_t enable;
} GRCAN_GR_INVERTER_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_GR_INVERTER_COMMAND_MSG) == 8, "GRCAN_GR_INVERTER_COMMAND_MSG must match its 8-byte frame");

/** Dashpanel Status */
typedef struct GRCAN_PACKED {
	/** If the TS Active button was pressed and released quickly If the TS Active button was pressed and released slowly If the RTD button was pressed and released quickly If the RTD button was
	 * pressed and released slowly If the BMS light is currently illuminated If the IMD light is currently illuminated If the BSPD light is currently illuminated If the traction control switch is
	 * currently engaged (Byte 0) */
	uint8_t ts_active_button_pressed_ts_active_button_long_press_rtd_button_pressed_rtd_button_long_press_bms_light_on_imd_light_on_bspd_light_on_traction_control_engaged;
	/** If the rumble effect for the light bar is active If the brake light is currently illuminated (Byte 1) */
	uint8_t rumble_active_brake_light_on;
	/** Percentage of the light bar that is green (Byte 2) */
	uint8_t percent_green;
	/** Percentage of the light bar that is red (Byte 3) */
	uint8_t percent_red;
} GRCAN_DASHPANEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_STATUS_MSG) == 4, "GRCAN_DASHPANEL_STATUS_MSG must match its 4-byte frame");

/** Dashpanel Command */
typedef struct GRCAN_PACKED {
	/** State of the BMS light State of the IMD light State of the BSPD light State of the brake light indicator If the rumble effect for the light bar is active (Byte 0) */
	uint8_t bms_light_on_imd_light_on_bspd_light_on_brake_light_on_rumble_active;
	/** Percentage of the light bar that is green (Byte 1) */
	uint8_t percent_green;
	/** Percentage of the light bar that is red (Byte 2) */
	uint8_t percent_red;
} GRCAN_DASHPANEL_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_COMMAND_MSG) == 3, "GRCAN_DASHPANEL_COMMAND_MSG must match its 3-byte frame");

/** ECU Data */
typedef struct GRCAN_PACKED {
	/** Front brake pressure (Byte 0) */
	uint16_t brake_f;
	/** Rear brake pressure (Byte 2) */
	uint16_t brake_r;
	/** Percentage of the accelerator travel that APPS 1 reports (Byte 4) */
	uint8_t apps_1_percentage;
	/** Percentage of the accelerator travel that APPS 2 reports (Byte 5) */
	uint8_t apps_2_percentage;
	/** Raw ADC counts for the steering angle (Byte 6) */
	uint16_t steering_angle;
} GRCAN_ECU_DATA_MSG;
_Static_assert(sizeof(GRCAN_ECU_DATA_MSG) == 8, "GRCAN_ECU_DATA_MSG must match its 8-byte frame");

/** ECU Config */
typedef struct GRCAN_PACKED {
	/** Brake BSE minimum to be counted as mechanical braking (Byte 0) */
	uint8_t brake_bse_minimum;
	/** BMS maximum threshold to be in an ongoing failure (Byte 1) */
	uint8_t bms_minimum_threshold;
	/** BMS minimum threshold to be in a latched failure (Byte 2) */
	uint8_t bms_maximum_threshold;
	/** IMD maximum threshold to be in an ongoing failure (Byte 3) */
	uint8_t imd_minimum_threshold;
	/** IMD minimum threshold to be in a latched failure (Byte 4) */
	uint8_t imd_maximum_threshold;
	/** BSPD maximum threshold to be in an ongoing failure (Byte 5) */
	uint8_t bspd_minimum_threshold;
	/** BSPD minimum threshold to be in a latched failure (Byte 6) */
	uint8_t bspd_maximum_threshold;
	/** Maximum precharge time (Byte 7) */
	uint8_t maximum_precharge_time;
} GRCAN_ECU_CONFIG_MSG;
_Static_assert(sizeof(GRCAN_ECU_CONFIG_MSG) == 8, "GRCAN_ECU_CONFIG_MSG must match its 8-byte frame");

/** Central Node Velocity */
typedef struct GRCAN_PACKED {
	/** Body frame forward velocity (Byte 0) */
	uint16_t u_velocity;
	/** Body frame right velocity (Byte 2) */
	uint16_t v_velocity;
	/** Body frame down velocity (Byte 4) */
	uint16_t w_velocity;
} GRCAN_CENTRAL_NODE_VELOCITY_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_VELOCITY_MSG) == 6, "GRCAN_CENTRAL_NODE_VELOCITY_MSG must match its 6-byte frame");

/** Central Node Latitude */
typedef struct GRCAN_PACKED {
	/** WGS84 latitude (Byte 0) */
	uint64_t latitude;
} GRCAN_CENTRAL_NODE_LATITUDE_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_LATITUDE_MSG) == 8, "GRCAN_CENTRAL_NODE_LATITUDE_MSG must match its 8-byte frame");

/** Central Node Longitude */
typedef struct GRCAN_PACKED {
	/** WGS84 longitude (Byte 0) */
	uint64_t longitude;
} GRCAN_CENTRAL_NODE_LONGITUDE_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_LONGITUDE_MSG) == 8, "GRCAN_CENTRAL_NODE_LONGITUDE_MSG must match its 8-byte frame");

/** Central Node Altitude */
typedef struct GRCAN_PACKED {
	/** WGS84 height above ellipsoid (Byte 0) */
	uint32_t altitude;
	/** Number of satellites used in the GNSS 1 solution (Byte 4) */
	uint8_t satellites_used;
	/** GNSS 1 fix type, see eGnssStatus (3: 3D, 12: RTK fix) (Bits 40-44) */
	unsigned int fix_type : 5;
	/** GNSS 1 status flags, see eGnssStatus (Bits 45-63) */
	unsigned int gnss_status_flags : 19;
} GRCAN_CENTRAL_NODE_ALTITUDE_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_ALTITUDE_MSG) == 8, "GRCAN_CENTRAL_NODE_ALTITUDE_MSG must match its 8-byte frame");

/** Central Node IMU X */
typedef struct GRCAN_PACKED {
	/** X axis angular rate, IMU frame (Byte 0) */
	uint16_t x_angular_rate;
	/** X axis acceleration, IMU frame (Byte 2) */
	uint16_t x_acceleration;
	/** IMU status flags, see eImuStatus (Byte 4) */
	uint32_t imu_status;
} GRCAN_CENTRAL_NODE_IMU_X_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_IMU_X_MSG) == 8, "GRCAN_CENTRAL_NODE_IMU_X_MSG must match its 8-byte frame");

/** Central Node IMU Y */
typedef struct GRCAN_PACKED {
	/** Y axis angular rate, IMU frame (Byte 0) */
	uint16_t y_angular_rate;
	/** Y axis acceleration, IMU frame (Byte 2) */
	uint16_t y_acceleration;
	/** IMU status flags, see eImuStatus (Byte 4) */
	uint32_t imu_status;
} GRCAN_CENTRAL_NODE_IMU_Y_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_IMU_Y_MSG) == 8, "GRCAN_CENTRAL_NODE_IMU_Y_MSG must match its 8-byte frame");

/** Central Node IMU Z */
typedef struct GRCAN_PACKED {
	/** Z axis angular rate, IMU frame (Byte 0) */
	uint16_t z_angular_rate;
	/** Z axis acceleration, IMU frame (Byte 2) */
	uint16_t z_acceleration;
	/** IMU status flags, see eImuStatus (Byte 4) */
	uint32_t imu_status;
} GRCAN_CENTRAL_NODE_IMU_Z_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_IMU_Z_MSG) == 8, "GRCAN_CENTRAL_NODE_IMU_Z_MSG must match its 8-byte frame");

/** Inboard Data */
typedef struct GRCAN_PACKED {
	/** Measured distance of the target (Byte 0) */
	uint16_t distance;
	/** Sigma estimator for the noise in reported target distance (Byte 2) */
	uint16_t sigma;
	/** See UM3177 Section 4.3 Table 7 (if bad other data sketchy) (Byte 4) */
	uint8_t range_status;
} GRCAN_INBOARD_DATA_MSG;
_Static_assert(sizeof(GRCAN_INBOARD_DATA_MSG) == 5, "GRCAN_INBOARD_DATA_MSG must match its 5-byte frame");

/** Steering Wheel Status */
typedef struct GRCAN_PACKED {
	/** If the left regen paddle is held, non-latching If the right regen paddle is held, non-latching If the launch control button is being held down (Byte 0) */
	uint8_t left_regen_paddle_held_right_regen_paddle_held_launch_control_engaged;
	/** Setting of the left dial Setting of the right dial (Byte 1) */
	uint8_t left_dial_setting_right_dial_setting;
} GRCAN_STEERING_WHEEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_STEERING_WHEEL_STATUS_MSG) == 2, "GRCAN_STEERING_WHEEL_STATUS_MSG must match its 2-byte frame");

/** Accelerator Pedal Position */
typedef struct GRCAN_PACKED {
	/** Percentage that the pedal is pressed as read by APPS 1 (Byte 0) */
	uint8_t apps_1_percentage;
	/** Percentage that the pedal is pressed as read by APPS 2 (Byte 1) */
	uint8_t apps_2_percentage;
	/** APPS 1 has been sensed as disconnected, an implausibility APPS 2 has been sensed as disconnected, an implausibility Over 10% travel and APPS signals disagree by over 10% (Byte 2) */
	uint8_t apps_1_disconnected_apps_2_disconnected_apps_signals_differ;
} GRCAN_ACCELERATOR_PEDAL_POSITION_MSG;
_Static_assert(sizeof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG) == 3, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG must match its 3-byte frame");

/** GLVPD Command */
typedef struct GRCAN_PACKED {
	/** Enable efuse 1 on mcu 1 Enable efuse 2 on mcu 1 Enable efuse 3 on mcu 1 Enable efuse 4 on mcu 1 Enable efuse 5 on mcu 2 Enable efuse 6 on mcu 2 Enable efuse 7 on mcu 2 Enable efuse 8 on
	 * mcu 2 (Byte 0) */
	uint8_t enable_efuse_1_enable_efuse_2_enable_efuse_3_enable_efuse_4_enable_efuse_5_enable_efuse_6_enable_efuse_7_enable_efuse_8;
	/** Enable efuse 9 on mcu 3 Enable efuse 10 on mcu 3 Enable efuse 11 on mcu 3 Enable efuse 12 on mcu 3 (Byte 1) */
	uint8_t enable_efuse_9_enable_efuse_10_enable_efuse_11_enable_efuse_12;
} GRCAN_GLVPD_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_COMMAND_MSG) == 2, "GRCAN_GLVPD_COMMAND_MSG must match its 2-byte frame");

/** RTD Speaker Command */
typedef struct GRCAN_PACKED {
	/** Index of the audio file on the SD card to begin playing (Byte 0) */
	uint8_t file_index;
	/** Length of time to play the audio file, 0 for until it ends Whether or not to play at maximum volume, true for quieter (Byte 1) */
	uint8_t duration_debug;
} GRCAN_RTD_SPEAKER_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_COMMAND_MSG) == 2, "GRCAN_RTD_SPEAKER_COMMAND_MSG must match its 2-byte frame");

/** RTD Speaker Status */
typedef struct GRCAN_PACKED {
	/** Index of the currenty playing audio file, 0 for not playing (Byte 0) */
	uint8_t file_index;
	/** Length of time to play the audio file, 0 for longer Last requested audio file not found, unable to play (Byte 1) */
	uint8_t duration_not_found;
} GRCAN_RTD_SPEAKER_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_STATUS_MSG) == 2, "GRCAN_RTD_SPEAKER_STATUS_MSG must match its 2-byte frame");

/** Radio */
typedef struct GRCAN_PACKED {
	/** 1: transmit, 0: don't When to time out an active transmission. 0 is the default timeout (Byte 0) */
	uint8_t transmit_transmit_timeout;
} GRCAN_RADIO_MSG;
_Static_assert(sizeof(GRCAN_RADIO_MSG) == 1, "GRCAN_RADIO_MSG must match its 1-byte frame");

/** GLVPD Input Status */
typedef struct GRCAN_PACKED {
	/** Input current from the GLV battery on mcu 2 (Byte 0) */
	uint16_t input_current;
	/** Input voltage from the GLV battery on mcu 2 (Byte 2) */
	uint8_t input_voltage;
} GRCAN_GLVPD_INPUT_STATUS_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_INPUT_STATUS_MSG) == 3, "GRCAN_GLVPD_INPUT_STATUS_MSG must match its 3-byte frame");

/** GLVPD Rail Status 1 */
typedef struct GRCAN_PACKED {
	/** Current draw through efuse 1 on mcu 1 (Bits 0-11) */
	unsigned int current_draw_1 : 12;
	/** If the supply is good on efuse 1 on mcu 1 (Bit 12) */
	unsigned int supply_good_1 : 1;
	/** If their is a fault on the efuse 1 on mcu 1 (Bit 13) */
	unsigned int efuse_1_faulted : 1;
	/** If efuse 1 on mcu 1 is enabled (Bit 14) */
	unsigned int efuse_1_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 2 on mcu 1 (Bits 16-27) */
	unsigned int current_draw_2 : 12;
	/** If the supply is good on efuse 2 on mcu 1 (Bit 28) */
	unsigned int supply_good_2 : 1;
	/** If their is a fault on efuse 2 on mcu 1 (Bit 29) */
	unsigned int efuse_2_faulted : 1;
	/** If efuse 2 on mcu 1 is enabled (Bit 30) */
	unsigned int efuse_2_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 3 on mcu 1 (Bits 32-43) */
	unsigned int current_draw_3 : 12;
	/** If the supply is good on efuse 3 on mcu 1 (Bit 44) */
	unsigned int supply_good_3 : 1;
	/** If their is a fault on efuse 3 on mcu 1 (Bit 45) */
	unsigned int efuse_3_faulted : 1;
	/** If efuse 3 on mcu 1 is enabled (Bit 46) */
	unsigned int efuse_3_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 4 on mcu 1 (Bits 48-59) */
	unsigned int current_draw_4 : 12;
	/** If the supply is good on efuse 4 on mcu 1 (Bit 60) */
	unsigned int supply_good_4 : 1;
	/** If their is a fault on efuse 4 on mcu 1 (Bit 61) */
	unsigned int efuse_4_faulted : 1;
	/** If efuse 4 on mcu 1 is enabled (Bit 62) */
	unsigned int efuse_4_enabled : 1;
	unsigned int : 1;
} GRCAN_GLVPD_RAIL_STATUS_1_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_1_MSG) == 8, "GRCAN_GLVPD_RAIL_STATUS_1_MSG must match its 8-byte frame");

/** GLVPD Rail Status 2 */
typedef struct GRCAN_PACKED {
	/** Current draw through efuse 5 on mcu 2 (Bits 0-11) */
	unsigned int current_draw_5 : 12;
	/** If the supply is good on efuse 5 on mcu 2 (Bit 12) */
	unsigned int supply_good_5 : 1;
	/** If their is a fault on the efuse 5 on mcu 2 (Bit 13) */
	unsigned int efuse_5_faulted : 1;
	/** If efuse 5 on mcu 2 is enabled (Bit 14) */
	unsigned int efuse_5_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 6 on mcu 2 (Bits 16-27) */
	unsigned int current_draw_6 : 12;
	/** If the supply is good on efuse 6 on mcu 2 (Bit 28) */
	unsigned int supply_good_6 : 1;
	/** If their is a fault on efuse 6 on mcu 2 (Bit 29) */
	unsigned int efuse_6_faulted : 1;
	/** If efuse 6 on mcu 2 is enabled (Bit 30) */
	unsigned int efuse_6_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 7 on mcu 2 (Bits 32-43) */
	unsigned int current_draw_7 : 12;
	/** If the supply is good on efuse 7 on mcu 2 (Bit 44) */
	unsigned int supply_good_7 : 1;
	/** If their is a fault on efuse 7 on mcu 2 (Bit 45) */
	unsigned int efuse_7_faulted : 1;
	/** If efuse 7 on mcu 2 is enabled (Bit 46) */
	unsigned int efuse_7_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 8 on mcu 2 (Bits 48-59) */
	unsigned int current_draw_8 : 12;
	/** If the supply is good on efuse 8 on mcu 2 (Bit 60) */
	unsigned int supply_good_8 : 1;
	/** If their is a fault on efuse 8 on mcu 2 (Bit 61) */
	unsigned int efuse_8_faulted : 1;
	/** If efuse 8 on mcu 2 is enabled (Bit 62) */
	unsigned int efuse_8_enabled : 1;
	unsigned int : 1;
} GRCAN_GLVPD_RAIL_STATUS_2_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_2_MSG) == 8, "GRCAN_GLVPD_RAIL_STATUS_2_MSG must match its 8-byte frame");

/** GLVPD Rail Status 3 */
typedef struct GRCAN_PACKED {
	/** Current draw through efuse 9 on mcu 3 (Bits 0-11) */
	unsigned int current_draw_9 : 12;
	/** If the supply is good on efuse 9 on mcu 3 (Bit 12) */
	unsigned int supply_good_9 : 1;
	/** If their is a fault on the efuse 9 on mcu 3 (Bit 13) */
	unsigned int efuse_9_faulted : 1;
	/** If efuse 9 on mcu 3 is enabled (Bit 14) */
	unsigned int efuse_9_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 10 on mcu 3 (Bits 16-27) */
	unsigned int current_draw_10 : 12;
	/** If the supply is good on efuse 10 on mcu 3 (Bit 28) */
	unsigned int supply_good_10 : 1;
	/** If their is a fault on efuse 10 on mcu 3 (Bit 29) */
	unsigned int efuse_10_faulted : 1;
	/** If efuse 10 on mcu 3 is enabled (Bit 30) */
	unsigned int efuse_10_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 11 on mcu 3 (Bits 32-43) */
	unsigned int current_draw_11 : 12;
	/** If the supply is good on efuse 11 on mcu 3 (Bit 44) */
	unsigned int supply_good_11 : 1;
	/** If their is a fault on efuse 11 on mcu 3 (Bit 45) */
	unsigned int efuse_11_faulted : 1;
	/** If efuse 11 on mcu 3 is enabled (Bit 46) */
	unsigned int efuse_11_enabled : 1;
	unsigned int : 1;
	/** Current draw through efuse 12 on mcu 3 (Bits 48-59) */
	unsigned int current_draw_12 : 12;
	/** If the supply is good on efuse 12 on mcu 3 (Bit 60) */
	unsigned int supply_good_12 : 1;
	/** If their is a fault on efuse 12 on mcu 3 (Bit 61) */
	unsigned int efuse_12_faulted : 1;
	/** If efuse 12 on mcu 3 is enabled (Bit 62) */
	unsigned int efuse_12_enabled : 1;
	unsigned int : 1;
} GRCAN_GLVPD_RAIL_STATUS_3_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_RAIL_STATUS_3_MSG) == 8, "GRCAN_GLVPD_RAIL_STATUS_3_MSG must match its 8-byte frame");

/** Outboard Data */
typedef struct GRCAN_PACKED {
	/** X acceleration (in the standard car coordinate plane) (Byte 0) */
	uint16_t x_acceleration;
	/** Y acceleration (in the standard car coordinate plane) (Byte 2) */
	uint16_t y_acceleration;
	/** Z acceleration (in the standard car coordinate plane) (Byte 4) */
	uint16_t z_acceleration;
	/** X roll rate (in the standard car coordinate plane) (Byte 6) */
	uint16_t x_gyroscope;
	/** Y roll rate (in the standard car coordinate plane) (Byte 8) */
	uint16_t y_gyroscope;
	/** Z roll rate (in the standard car coordinate plane) (Byte 10) */
	uint16_t z_gyroscope;
	/** Absolute value of the calculated wheel speed (Byte 12) */
	uint16_t wheel_speed;
	/** X acceleration measurement has been saturated Y acceleration measurement has been saturated Z acceleration measurement has been saturated X roll rate measurement has been saturated Y roll
	 * rate measurement has been saturated Z roll rate measurement has been saturated The IMU rejected the configuration (other data sketchy) The IMU reported a fatal internal error (drop IMU
	 * data) (Byte 14) */
	uint8_t x_acceleration_saturated_y_acceleration_saturated_z_acceleration_saturated_x_gyroscope_saturated_y_gyroscope_saturated_z_gyroscope_saturated_bmi_configuration_error_bmi_fatal_error;
	/** Reserved (Byte 15) */
	uint8_t reserved;
} GRCAN_OUTBOARD_DATA_MSG;
_Static_assert(sizeof(GRCAN_OUTBOARD_DATA_MSG) == 16, "GRCAN_OUTBOARD_DATA_MSG must match its 16-byte frame");

/** Suspension Data */
typedef struct GRCAN_PACKED {
	/** Heave spring linpot measured distance, 0 is disconnected (Bits 0-11) */
	unsigned int heave_distance : 12;
	/** Roll spring linpot measured distance, 0 is disconnected (Bits 12-23) */
	unsigned int roll_distance : 12;
	/** Load measured on the left pushrod, 0 is disconnected (Bits 24-35) */
	unsigned int left_pushrod_load : 12;
	/** Load measured on the right pushrod, 0 is disconnected (Bits 36-47) */
	unsigned int right_pushrod_load : 12;
} GRCAN_SUSPENSION_DATA_MSG;
_Static_assert(sizeof(GRCAN_SUSPENSION_DATA_MSG) == 6, "GRCAN_SUSPENSION_DATA_MSG must match its 6-byte frame");

/** Central Node INS Status */
typedef struct GRCAN_PACKED {
	/** INS status flags, see eInsStatusFlags (Byte 0) */
	uint32_t ins_status;
	/** Hardware status flags, see eHdwStatusFlags (Byte 4) */
	uint32_t hardware_status;
} GRCAN_CENTRAL_NODE_INS_STATUS_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_INS_STATUS_MSG) == 8, "GRCAN_CENTRAL_NODE_INS_STATUS_MSG must match its 8-byte frame");

/** Central Node Orientation */
typedef struct GRCAN_PACKED {
	/** Roll with respect to NED (Byte 0) */
	uint16_t roll;
	/** Pitch with respect to NED (Byte 2) */
	uint16_t pitch;
	/** Yaw (heading) with respect to NED (Byte 4) */
	uint16_t yaw;
} GRCAN_CENTRAL_NODE_ORIENTATION_MSG;
_Static_assert(sizeof(GRCAN_CENTRAL_NODE_ORIENTATION_MSG) == 6, "GRCAN_CENTRAL_NODE_ORIENTATION_MSG must match its 6-byte frame");

#endif
