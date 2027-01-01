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
	/** ECU State (Bit 0) */
	unsigned int glv_off : 1;
	/** ECU State (Bit 1) */
	unsigned int glv_on : 1;
	/** ECU State (Bit 2) */
	unsigned int precharge_engaged : 1;
	/** ECU State (Bit 3) */
	unsigned int precharge_complete : 1;
	/** ECU State (Bit 4) */
	unsigned int drive_active : 1;
	/** ECU State (Bit 5) */
	unsigned int ts_discharge : 1;
	unsigned int : 2;
	/** Max inverter forward current (0-12) (Bits 8-11) */
	unsigned int power_level : 4;
	/** Max inverter regen current (Bits 12-15) */
	unsigned int regen_level : 4;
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
	/** If the traction control is active or not (Bit 8) */
	unsigned int traction_control : 1;
	/** If the launch control is active or not (Bit 9) */
	unsigned int launch_control : 1;
	/** If the the throttle is blocked or not via BSE/APPS (Bit 10) */
	unsigned int bse_apps_violation : 1;
	/** If the the BMS has tripped the SDC or not (Bit 11) */
	unsigned int bms_tripped : 1;
	/** If the the IMD has tripped the SDC or not (Bit 12) */
	unsigned int imd_tripped : 1;
	/** If the the BSPD has tripped the SDC or not (Bit 13) */
	unsigned int bspd_tripped : 1;
	/** If the boot-only lamp check is in progress or not (Bit 14) */
	unsigned int lamp_check : 1;
	/** If the APPS has been detected as implausible (Bit 15) */
	unsigned int apps_implausibility : 1;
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
	/** Over temp (>60c) (Bit 40) */
	unsigned int over_temp_error : 1;
	/** Over voltage (>4.2v per cell) (Bit 41) */
	unsigned int over_voltage_error : 1;
	/** Under voltage (<2.5v per cell) (Bit 42) */
	unsigned int under_voltage_error : 1;
	/** Over current (discharge) (Bit 43) */
	unsigned int over_current_error : 1;
	/** Under current (charging) (Bit 44) */
	unsigned int under_current_error : 1;
	/** 20v GLV too low (<15?) (Bit 45) */
	unsigned int under_voltage_20v_warning : 1;
	/** 12v GLV too low (<10?) (Bit 46) */
	unsigned int under_voltage_12v_warning : 1;
	/** SDC too low (<9?) (Bit 47) */
	unsigned int under_voltage_sdc_warning : 1;
	/** Precharge timed out (Bit 48) */
	unsigned int precharge_error : 1;
	/** 0: Open 1: Closed (Bit 49) */
	unsigned int ir_minus_precharge_state : 1;
	/** 0: Open 1: Closed (Bit 50) */
	unsigned int ir_plus_state : 1;
	/** 0: Open 1: Closed (Bit 51) */
	unsigned int software_latch : 1;
	unsigned int : 4;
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
	/** TS above set max voltage (Bit 8) */
	unsigned int over_voltage_fault : 1;
	/** TS below set min voltage (Bit 9) */
	unsigned int under_voltage_fault : 1;
	/** Inverter over set max temperature (Bit 10) */
	unsigned int inverter_overtemp_fault : 1;
	/** Motor over set max temperature (Bit 11) */
	unsigned int motor_overtemp_fault : 1;
	/** Mosfet or mosfet drive error (Bit 12) */
	unsigned int transistor_fault : 1;
	/** Encoder communication or calc error (Bit 13) */
	unsigned int encoder_fault : 1;
	/** CAN message error or timeout (Bit 14) */
	unsigned int can_fault : 1;
	unsigned int : 1;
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
	/** If the TS Active button was pressed and released quickly (Bit 0) */
	unsigned int ts_active_button_pressed : 1;
	/** If the TS Active button was pressed and released slowly (Bit 1) */
	unsigned int ts_active_button_long_press : 1;
	/** If the RTD button was pressed and released quickly (Bit 2) */
	unsigned int rtd_button_pressed : 1;
	/** If the RTD button was pressed and released slowly (Bit 3) */
	unsigned int rtd_button_long_press : 1;
	/** If the BMS light is currently illuminated (Bit 4) */
	unsigned int bms_light_on : 1;
	/** If the IMD light is currently illuminated (Bit 5) */
	unsigned int imd_light_on : 1;
	/** If the BSPD light is currently illuminated (Bit 6) */
	unsigned int bspd_light_on : 1;
	/** If the traction control switch is currently engaged (Bit 7) */
	unsigned int traction_control_engaged : 1;
	/** If the rumble effect for the light bar is active (Bit 8) */
	unsigned int rumble_active : 1;
	/** If the brake light is currently illuminated (Bit 9) */
	unsigned int brake_light_on : 1;
	unsigned int : 6;
	/** Percentage of the light bar that is green (Byte 2) */
	uint8_t percent_green;
	/** Percentage of the light bar that is red (Byte 3) */
	uint8_t percent_red;
} GRCAN_DASHPANEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_DASHPANEL_STATUS_MSG) == 4, "GRCAN_DASHPANEL_STATUS_MSG must match its 4-byte frame");

/** Dashpanel Command */
typedef struct GRCAN_PACKED {
	/** State of the BMS light (Bit 0) */
	unsigned int bms_light_on : 1;
	/** State of the IMD light (Bit 1) */
	unsigned int imd_light_on : 1;
	/** State of the BSPD light (Bit 2) */
	unsigned int bspd_light_on : 1;
	/** State of the brake light indicator (Bit 3) */
	unsigned int brake_light_on : 1;
	/** If the rumble effect for the light bar is active (Bit 4) */
	unsigned int rumble_active : 1;
	unsigned int : 3;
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
	/** If the left regen paddle is held, non-latching (Bit 0) */
	unsigned int left_regen_paddle_held : 1;
	/** If the right regen paddle is held, non-latching (Bit 1) */
	unsigned int right_regen_paddle_held : 1;
	/** If the launch control button is being held down (Bit 2) */
	unsigned int launch_control_engaged : 1;
	unsigned int : 5;
	/** Setting of the left dial (Bits 8-11) */
	unsigned int left_dial_setting : 4;
	/** Setting of the right dial (Bits 12-15) */
	unsigned int right_dial_setting : 4;
} GRCAN_STEERING_WHEEL_STATUS_MSG;
_Static_assert(sizeof(GRCAN_STEERING_WHEEL_STATUS_MSG) == 2, "GRCAN_STEERING_WHEEL_STATUS_MSG must match its 2-byte frame");

/** Accelerator Pedal Position */
typedef struct GRCAN_PACKED {
	/** Percentage that the pedal is pressed as read by APPS 1 (Byte 0) */
	uint8_t apps_1_percentage;
	/** Percentage that the pedal is pressed as read by APPS 2 (Byte 1) */
	uint8_t apps_2_percentage;
	/** APPS 1 has been sensed as disconnected, an implausibility (Bit 16) */
	unsigned int apps_1_disconnected : 1;
	/** APPS 2 has been sensed as disconnected, an implausibility (Bit 17) */
	unsigned int apps_2_disconnected : 1;
	/** Over 10% travel and APPS signals disagree by over 10% (Bit 18) */
	unsigned int apps_signals_differ : 1;
	unsigned int : 5;
} GRCAN_ACCELERATOR_PEDAL_POSITION_MSG;
_Static_assert(sizeof(GRCAN_ACCELERATOR_PEDAL_POSITION_MSG) == 3, "GRCAN_ACCELERATOR_PEDAL_POSITION_MSG must match its 3-byte frame");

/** GLVPD Command */
typedef struct GRCAN_PACKED {
	/** Enable efuse 1 on mcu 1 (Bit 0) */
	unsigned int enable_efuse_1 : 1;
	/** Enable efuse 2 on mcu 1 (Bit 1) */
	unsigned int enable_efuse_2 : 1;
	/** Enable efuse 3 on mcu 1 (Bit 2) */
	unsigned int enable_efuse_3 : 1;
	/** Enable efuse 4 on mcu 1 (Bit 3) */
	unsigned int enable_efuse_4 : 1;
	/** Enable efuse 5 on mcu 2 (Bit 4) */
	unsigned int enable_efuse_5 : 1;
	/** Enable efuse 6 on mcu 2 (Bit 5) */
	unsigned int enable_efuse_6 : 1;
	/** Enable efuse 7 on mcu 2 (Bit 6) */
	unsigned int enable_efuse_7 : 1;
	/** Enable efuse 8 on mcu 2 (Bit 7) */
	unsigned int enable_efuse_8 : 1;
	/** Enable efuse 9 on mcu 3 (Bit 8) */
	unsigned int enable_efuse_9 : 1;
	/** Enable efuse 10 on mcu 3 (Bit 9) */
	unsigned int enable_efuse_10 : 1;
	/** Enable efuse 11 on mcu 3 (Bit 10) */
	unsigned int enable_efuse_11 : 1;
	/** Enable efuse 12 on mcu 3 (Bit 11) */
	unsigned int enable_efuse_12 : 1;
	unsigned int : 4;
} GRCAN_GLVPD_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_GLVPD_COMMAND_MSG) == 2, "GRCAN_GLVPD_COMMAND_MSG must match its 2-byte frame");

/** RTD Speaker Command */
typedef struct GRCAN_PACKED {
	/** Index of the audio file on the SD card to begin playing (Byte 0) */
	uint8_t file_index;
	/** Length of time to play the audio file, 0 for until it ends (Bits 8-14) */
	unsigned int duration : 7;
	/** Whether or not to play at maximum volume, true for quieter (Bit 15) */
	unsigned int debug : 1;
} GRCAN_RTD_SPEAKER_COMMAND_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_COMMAND_MSG) == 2, "GRCAN_RTD_SPEAKER_COMMAND_MSG must match its 2-byte frame");

/** RTD Speaker Status */
typedef struct GRCAN_PACKED {
	/** Index of the currenty playing audio file, 0 for not playing (Byte 0) */
	uint8_t file_index;
	/** Length of time to play the audio file, 0 for longer (Bits 8-14) */
	unsigned int duration : 7;
	/** Last requested audio file not found, unable to play (Bit 15) */
	unsigned int not_found : 1;
} GRCAN_RTD_SPEAKER_STATUS_MSG;
_Static_assert(sizeof(GRCAN_RTD_SPEAKER_STATUS_MSG) == 2, "GRCAN_RTD_SPEAKER_STATUS_MSG must match its 2-byte frame");

/** Radio */
typedef struct GRCAN_PACKED {
	/** 1: transmit, 0: don't (Bit 0) */
	unsigned int transmit : 1;
	/** When to time out an active transmission. 0 is the default timeout (Bits 1-7) */
	unsigned int transmit_timeout : 7;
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
	/** X acceleration measurement has been saturated (Bit 112) */
	unsigned int x_acceleration_saturated : 1;
	/** Y acceleration measurement has been saturated (Bit 113) */
	unsigned int y_acceleration_saturated : 1;
	/** Z acceleration measurement has been saturated (Bit 114) */
	unsigned int z_acceleration_saturated : 1;
	/** X roll rate measurement has been saturated (Bit 115) */
	unsigned int x_gyroscope_saturated : 1;
	/** Y roll rate measurement has been saturated (Bit 116) */
	unsigned int y_gyroscope_saturated : 1;
	/** Z roll rate measurement has been saturated (Bit 117) */
	unsigned int z_gyroscope_saturated : 1;
	/** The IMU rejected the configuration (other data sketchy) (Bit 118) */
	unsigned int bmi_configuration_error : 1;
	/** The IMU reported a fatal internal error (drop IMU data) (Bit 119) */
	unsigned int bmi_fatal_error : 1;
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
