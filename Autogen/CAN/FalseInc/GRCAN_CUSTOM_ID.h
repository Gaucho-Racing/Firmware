/**
 * @file GRCAN_CUSTOM_ID.h
 * @brief Gaucho Racing GR27 Third-Party / Vendor Custom CAN Identifier Definitions.
 *
 * Defines verified CAN identifiers for all five vendor-supplied nodes listed as
 * `GR ID = N/A` in `initcanspec27/nodes.md`:
 *
 * 1. **DTI HV-500 Inverter** (`Primary` bus, CAN 2.0B @ 1 Mbps, 29-bit Extended,
 *    Node ID `0x16` = 22, Big-Endian Motorola):
 *    - Protocol: **DTI CAN2 Map V2.4**.
 *    - Frame ID formula: `(packet_id << 8) | 0x16`.
 *    - Commands  (`ECU -> DTI`): PIDs `0x01..0x0C` -> `0x00000116..0x00000C16` (12 commands).
 *    - Telemetry (`DTI -> Bus`): PIDs `0x20..0x24` -> `0x00002016..0x00002416`.
 *    - `DTI_DATA_5_CAN_ID` (`0x00002416`) Byte 7 reports CAN map version `24`.
 *
 * 2. **2026 FSAE EV Standard Energy Meter** (`Charging` bus, 500 kbps FIXED,
 *    **11-bit Standard IDs**, Little-Endian Intel):
 *    - `0x10D` Meas (EM -> Bus), `0x40D` Status (EM -> Bus), `0x60D` Temp
 *      (ACU -> EM, **REQUIRED >= 4 Hz**), `0x30D`/`0x30E` Team Data (Optional).
 *    - Requires 11-bit Standard ID (`FDCAN_STANDARD_ID`) support in `CubeCAN`.
 *
 * 3. **Elcon / TC Charger HK-LF-540-14** (`Charging` bus, 29-bit Extended J1939,
 *    Big-Endian Motorola):
 *    - `0x1806E5F4` Control (ACU/BMS `0xF4` -> Charger `0xE5`; byte 4: `0`=Start, `1`=Stop).
 *    - `0x18FF50E5` Data (Charger `0xE5` -> Broadcast `0x50`).
 *
 * 4. **Bender ISOMETER iso175 IMD** (`Charging` bus, 29-bit Extended SAE J1939,
 *    default SA `0xF4`, Little-Endian Intel, D00415_03_N_XXEN 07.2025):
 *    - Warning: Bender iso175 reserves `0x400`, `0x401`, `0x410`, `0x500`, `0x501`,
 *      `0x510` for internal diagnostics — do not transmit on those IDs.
 *
 * 5. **Central Node — Inertial Sense IG-2-IMX-5 GPS/INS** (`Primary` bus, CAN 2.0B
 *    @ 1 Mbps, 29-bit Extended IDs, Little-Endian Intel):
 *    - Assigned block **`0x10000000 .. 0x1000001A`** (`0x10000000 | cid`,
 *      matching Inertial Sense SDK `enum can_cid_t` indices `0..26` 1-to-1):
 *      (a) Bit 28 = `1` -> zero collision with GR27 native frames (bit 28 = `0`),
 *          DTI HV-500 (`0x0000xxxx`), and J1939 (`0x18...`/`0x1C...`).
 *      (b) Lower CAN arbitration priority than DTI and GR27 control/safety frames.
 *      (c) `> 0x7FF` forces IMX-5 to transmit 29-bit Extended frames automatically.
 *      (d) Capturable in a single STM32 FDCAN extended range filter
 *          (`0x10000000 .. 0x1000001A`) or mask filter (`0x10000000 / 0x1FFFFFE0`).
 *      (e) Configure `DID_CAN_CONFIG.can_transmit_address[cid] = 0x10000000 + cid`
 *          and Save Persistent in EvalTool/CLTool.
 *
 * Target toolchain: GNU C11 (`arm-none-eabi-gcc` on STM32, host `gcc` for HOOTL).
 */

#ifndef GRCAN_CUSTOM_ID_H
#define GRCAN_CUSTOM_ID_H

#include <stdint.h>

/**
 * @brief Third-party vendor CAN identifiers (29-bit Extended and 11-bit Standard).
 * @note All values fit within positive signed 32-bit `int` (`<= 0x7FFFFFFF`).
 */
typedef enum {
	/* =========================================================================
	 * DTI HV-500 Inverter — CAN2 Map V2.4 (Node ID 0x16 = 22)
	 * Bus: Primary (1 Mbps, CAN 2.0B) | 29-bit Extended | BIG-ENDIAN (Motorola)
	 * Formula: (packet_id << 8) | 0x16
	 * ========================================================================= */

	/* --- Commands: ECU -> DTI (PIDs 0x01..0x0C; 12 commands) --- */

	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x01: Set AC current (i16 * 0.1 Apk). */
	DTI_SET_AC_CURRENT_CAN_ID = 0x00000116,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x02: Set brake current (i16 * 0.1 Apk, positive only). */
	DTI_SET_BRAKE_CURRENT_CAN_ID = 0x00000216,
	/** [29-bit Ext | ECU -> DTI | 4B/8B BE] V2.4 PID 0x03: Set speed / ERPM (i32 * 1 ERPM). */
	DTI_SET_ERPM_CAN_ID = 0x00000316,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x04: Set rotor position (i16 * 0.1 deg, 0..359.9 deg). */
	DTI_SET_POSITION_CAN_ID = 0x00000416,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x05: Set relative AC current (i16 * 0.001, -1..+1). */
	DTI_SET_REL_AC_CURRENT_CAN_ID = 0x00000516,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x06: Set relative brake current (i16 * 0.001, 0..+1). */
	DTI_SET_REL_BRAKE_CURRENT_CAN_ID = 0x00000616,
	/** [29-bit Ext | ECU -> DTI | 1B/8B]    V2.4 PID 0x07: Set digital outputs (u8 bits 0..3 = DO1..DO4). */
	DTI_SET_DIGITAL_OUT_CAN_ID = 0x00000716,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x08: Set max AC current (i16 * 0.1 Apk, >= 0). */
	DTI_SET_MAX_AC_CURRENT_CAN_ID = 0x00000816,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x09: Set max AC brake current (i16 * 0.1 Apk, <= 0). */
	DTI_SET_MAX_AC_BRAKE_CURRENT_CAN_ID = 0x00000916,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x0A: Set max DC current (i16 * 0.1 Adc, >= 0). */
	DTI_SET_MAX_DC_CURRENT_CAN_ID = 0x00000A16,
	/** [29-bit Ext | ECU -> DTI | 2B/8B BE] V2.4 PID 0x0B: Set max DC brake current (i16 * 0.1 Adc, <= 0). */
	DTI_SET_MAX_DC_BRAKE_CURRENT_CAN_ID = 0x00000B16,
	/** [29-bit Ext | ECU -> DTI | 1B/8B]    V2.4 PID 0x0C: Set drive enable (u8: 0x01 = enable, other = disable). */
	DTI_SET_DRIVE_ENABLE_CAN_ID = 0x00000C16,

	/* --- Telemetry: DTI -> Bus (PIDs 0x20..0x24) --- */

	/** [29-bit Ext | DTI -> Bus | 8B BE] V2.4 PID 0x20: Motion & voltage (ERPM i32, Duty i16*0.1%, DC Voltage i16*1V). */
	DTI_DATA_1_CAN_ID = 0x00002016,
	/** [29-bit Ext | DTI -> Bus | 8B BE] V2.4 PID 0x21: Currents (AC current i16*0.1Apk, DC current i16*0.1Adc). */
	DTI_DATA_2_CAN_ID = 0x00002116,
	/** [29-bit Ext | DTI -> Bus | 8B BE] V2.4 PID 0x22: Temps & fault (Inverter temp i16*0.1C, Motor temp i16*0.1C, Fault u8). */
	DTI_DATA_3_CAN_ID = 0x00002216,
	/** [29-bit Ext | DTI -> Bus | 8B BE] V2.4 PID 0x23: FOC currents (Id i32*0.01Apk, Iq i32*0.01Apk). */
	DTI_DATA_4_CAN_ID = 0x00002316,
	/** [29-bit Ext | DTI -> Bus | 8B BE] V2.4 PID 0x24: Inputs & status (Throttle, Brake, DIO, Drive Enable, Limits, Map Ver=24). */
	DTI_DATA_5_CAN_ID = 0x00002416,

	/* =========================================================================
	 * 2026 FSAE EV Standard Energy Meter (Manual 10.27.2026)
	 * Bus: Charging (500 kbps FIXED) | 11-bit STANDARD ID | LITTLE-ENDIAN
	 * ========================================================================= */

	/** [11-bit STD | EM -> Bus | 20 ms | 8B LE] Measurement: float Current [A], float Voltage [V]. */
	EM_MEAS_CAN_ID = 0x10D,
	/** [11-bit STD | Team -> EM | Optional | 8B LE] Team Data 1: int32 Signal 1, int32 Signal 2. */
	EM_TEAM_DATA_1_CAN_ID = 0x30D,
	/** [11-bit STD | Team -> EM | Optional | 8B LE] Team Data 2: int32 Signal 3, int32 Signal 4. */
	EM_TEAM_DATA_2_CAN_ID = 0x30E,
	/** [11-bit STD | EM -> Bus | 100 ms | 8B LE] Status: 4-bit flags (byte 0) + float Energy [Whr] (bytes 1-4). */
	EM_STATUS_CAN_ID = 0x40D,
	/** [11-bit STD | ACU -> EM | REQUIRED >= 4 Hz | 8B LE] Temperature: 3x u16 Max/Min/Avg cell temp (0.1 degC/bit). */
	EM_TEMP_CAN_ID = 0x60D,

	/* =========================================================================
	 * Central Node — Inertial Sense IG-2-IMX-5 GPS/INS (Classic CAN 2.0B)
	 * Bus: Primary (1 Mbps, CAN 2.0B) | 29-bit Extended | LITTLE-ENDIAN
	 * Formula: 0x10000000 | can_cid_t (indices 0..26, matches SDK data_sets.h)
	 * ========================================================================= */

	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 0:  GPS week & time-of-week ms (`is_can_time`). */
	IMX_INS_TIME_CAN_ID = 0x10000000,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 1:  INS & hardware status flags (`is_can_ins_status`). */
	IMX_INS_STATUS_CAN_ID = 0x10000001,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 2:  Euler roll/pitch/yaw NED, rad*1e4 (`is_can_ins_euler`). */
	IMX_INS_EULER_CAN_ID = 0x10000002,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 3:  NED-to-body quaternion *1e4 (`is_can_ins_quatn2b`). */
	IMX_INS_QUATN2B_CAN_ID = 0x10000003,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 4:  ECEF-to-body quaternion *1e4 (`is_can_ins_quate2b`). */
	IMX_INS_QUATE2B_CAN_ID = 0x10000004,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 5:  Body-frame velocity U,V,W m/s*100 (`is_can_uvw`). */
	IMX_INS_UVW_CAN_ID = 0x10000005,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 6:  ECEF velocity m/s*100 (`is_can_ve`). */
	IMX_INS_VE_CAN_ID = 0x10000006,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 7:  WGS84 latitude deg, double (`is_can_ins_lat`). */
	IMX_INS_LAT_CAN_ID = 0x10000007,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 8:  WGS84 longitude deg, double (`is_can_ins_lon`). */
	IMX_INS_LON_CAN_ID = 0x10000008,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 9:  WGS84 altitude m + GNSS status (`is_can_ins_alt`). */
	IMX_INS_ALT_CAN_ID = 0x10000009,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 10: NED North & East offset m (`is_can_north_east`). */
	IMX_INS_NORTH_EAST_CAN_ID = 0x1000000A,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 11: NED Down offset m + INS status (`is_can_down`). */
	IMX_INS_DOWN_CAN_ID = 0x1000000B,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 12: ECEF X position m, double (`is_can_ecef_x`). */
	IMX_INS_ECEF_X_CAN_ID = 0x1000000C,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 13: ECEF Y position m, double (`is_can_ecef_y`). */
	IMX_INS_ECEF_Y_CAN_ID = 0x1000000D,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 14: ECEF Z position m, double (`is_can_ecef_z`). */
	IMX_INS_ECEF_Z_CAN_ID = 0x1000000E,
	/** [29-bit Ext | IMX-5 -> Bus | 4B LE] CID 15: Height above MSL m, float (`is_can_msl`). */
	IMX_INS_MSL_CAN_ID = 0x1000000F,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 16: Preintegrated IMU X delta theta/vel + dt (`is_can_preint_imu_px`). */
	IMX_PREINT_PX_CAN_ID = 0x10000010,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 17: Preintegrated IMU Y delta theta/vel + dt (`is_can_preint_imu_qy`). */
	IMX_PREINT_QY_CAN_ID = 0x10000011,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 18: Preintegrated IMU Z delta theta/vel + dt (`is_can_preint_imu_rz`). */
	IMX_PREINT_RZ_CAN_ID = 0x10000012,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 19: Dual IMU X gyro/accel + status (`is_can_dual_imu_px`). */
	IMX_DUAL_PX_CAN_ID = 0x10000013,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 20: Dual IMU Y gyro/accel + status (`is_can_dual_imu_qy`). */
	IMX_DUAL_QY_CAN_ID = 0x10000014,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 21: Dual IMU Z gyro/accel + status (`is_can_dual_imu_rz`). */
	IMX_DUAL_RZ_CAN_ID = 0x10000015,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 22: GNSS 1 fix status & CNO mean (`is_can_gnss_pos_status`). */
	IMX_GNSS1_POS_CAN_ID = 0x10000016,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 23: GNSS 2 fix status & CNO mean (`is_can_gnss_pos_status`). */
	IMX_GNSS2_POS_CAN_ID = 0x10000017,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 24: GNSS 1 RTK relative positioning (`is_can_gnss_rtk_rel`). */
	IMX_GNSS1_RTK_POS_REL_CAN_ID = 0x10000018,
	/** [29-bit Ext | IMX-5 -> Bus | 8B LE] CID 25: GNSS 2 RTK compassing relative (`is_can_gnss_rtk_rel`). */
	IMX_GNSS2_RTK_CMP_REL_CAN_ID = 0x10000019,
	/** [29-bit Ext | IMX-5 -> Bus | 6B LE] CID 26: INS roll + dual IMU roll rates (`is_can_roll_rollRate`). */
	IMX_ROLL_ROLLRATE_CAN_ID = 0x1000001A,

	/* =========================================================================
	 * Elcon / TC Charger HK-LF-540-14 (Elcon CAN Spec Doc 0010 Ver 0A)
	 * Bus: Charging | 29-bit Extended J1939 | BIG-ENDIAN (Motorola)
	 * ========================================================================= */

	/** [29-bit Ext J1939 | ACU/BMS (0xF4) -> Charger (0xE5) | 8B BE] Max V (0.1V), Max I (0.1A), Control (0=Start, 1=Stop). */
	CHARGER_CONTROL_CAN_ID = 0x1806E5F4,
	/** [29-bit Ext J1939 | Charger (0xE5) -> Broadcast (0x50) | 8B BE] Out V (0.1V), Out I (0.1A), Status flags. */
	CHARGER_DATA_CAN_ID = 0x18FF50E5,

	/* =========================================================================
	 * Bender ISOMETER iso175 IMD (SAE J1939, D00415_03_N_XXEN 07.2025)
	 * Bus: Charging | 29-bit Extended J1939 | SA 0xF4 | LITTLE-ENDIAN
	 * ========================================================================= */

	/** [29-bit Ext J1939 | Host (0x17) -> IMD | 3B] Read PGN_Info_xx request (`[0x00..0x04, 0xFF, 0x00]`). */
	IMD_PGN_REQUEST_CAN_ID = 0x18EAFF17,
	/** [29-bit Ext J1939 | Host (0xFE) -> IMD (0xF4) | 1-3B LE] Parameter GET/SET/CTL request (PGN 0xEFF4). */
	IMD_REQUEST_CAN_ID = 0x18EFF4FE,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Host (0xFE) | 8B LE] Parameter response / error (PGN 0xEFFE). */
	IMD_RESPONSE_CAN_ID = 0x18EFFEF4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B LE] PGN_Info_General (PGN 65281 / 0xFF01, default 100 ms). */
	IMD_GENERAL_CAN_ID = 0x18FF01F4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B LE] PGN_Info_IsolationDetail (PGN 65282 / 0xFF02). */
	IMD_ISOLATION_INFO_CAN_ID = 0x18FF02F4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B LE] PGN_Info_Voltage (PGN 65283 / 0xFF03). */
	IMD_VOLTAGE_CAN_ID = 0x18FF03F4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B LE] PGN_Info_IT-System (PGN 65284 / 0xFF04). */
	IMD_IT_SYSTEM_CAN_ID = 0x18FF04F4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B] TP.DT multi-packet data for DeviceInfo (PGN 0xFF00). */
	IMD_DEVICE_INFO_DT_CAN_ID = 0x1CEBFFF4,
	/** [29-bit Ext J1939 | IMD (0xF4) -> Bus | 8B] TP.CM_BAM announce for DeviceInfo (PGN 0xFF00). */
	IMD_DEVICE_INFO_BAM_CAN_ID = 0x1CECFFF4,
} GRCAN_CUSTOM_ID;

_Static_assert(sizeof(GRCAN_CUSTOM_ID) == sizeof(uint32_t),
	       "GRCAN_CUSTOM_ID must be 32 bits wide to hold 29-bit extended CAN IDs");

#endif /* GRCAN_CUSTOM_ID_H */
