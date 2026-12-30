#include <assert.h>

#include "FalseInc_Disclaimer.h"

#ifndef GRCAN_MSG_ID_H
#define GRCAN_MSG_ID_H

/**
 * @brief GR27 12-bit CAN message identifiers (`0x000..0xFFF`).
 */
typedef enum {
	/** Debug 2.0B | ANY -> DEBUG | Primary / Charging | 0-8 bytes (non-null-terminated ASCII) */
	GRCAN_DEBUG_2_0B = 0x000,
	/** Debug FEFF | ANY -> DEBUG | Data (CAN FD) | 0-64 bytes (non-null-terminated ASCII) */
	GRCAN_DEBUG_FEFF = 0x001,
	/** Heartbeat | ANY -> DEBUG | Primary / Charging / Data | 0 bytes (empty frame) */
	GRCAN_HEARTBEAT = 0x002,

	/** ECU Status 1 | ECU -> ALL | Primary | 8 bytes */
	GRCAN_ECU_STATUS_1 = 0x003,
	/** ECU Status 2 | ECU -> ALL | Primary | 8 bytes */
	GRCAN_ECU_STATUS_2 = 0x004,
	/** ECU Status 3 | ECU -> ALL | Primary | 4 bytes */
	GRCAN_ECU_STATUS_3 = 0x005,

	/** ACU Status 1 | ACU -> ALL | Primary / Charging | 8 bytes */
	GRCAN_ACU_STATUS_1 = 0x007,
	/** ACU Status 2 | ACU -> ALL | Primary / Charging | 7 bytes */
	GRCAN_ACU_STATUS_2 = 0x008,
	/** ACU Status 3 | ACU -> ALL | Primary / Charging | 8 bytes */
	GRCAN_ACU_STATUS_3 = 0x009,
	/** ACU Precharge | ECU/CCU -> ACU | Primary / Charging | 1 byte */
	GRCAN_ACU_PRECHARGE = 0x00A,
	/** ACU Config Charge Parameters | ECU/CCU -> ACU | Primary / Charging | 4 bytes */
	GRCAN_ACU_CONFIG_CHG_PARAMS = 0x00B,
	/** ACU Config Operation Parameters | ECU/CCU -> ACU | Primary / Charging | 2 bytes */
	GRCAN_ACU_CONFIG_OP_PARAMS = 0x00C,
	/** ACU Cell Data 1 (Cells 0-31) | ACU -> ALL | Data (CAN FD) | 64 bytes */
	GRCAN_ACU_CELL_DATA_1 = 0x00D,
	/** ACU Cell Data 2 (Cells 32-63) | ACU -> ALL | Data (CAN FD) | 64 bytes */
	GRCAN_ACU_CELL_DATA_2 = 0x00E,
	/** ACU Cell Data 3 (Cells 64-95) | ACU -> ALL | Data (CAN FD) | 64 bytes */
	GRCAN_ACU_CELL_DATA_3 = 0x00F,
	/** ACU Cell Data 4 (Cells 96-127) | ACU -> ALL | Data (CAN FD) | 64 bytes */
	GRCAN_ACU_CELL_DATA_4 = 0x010,
	/** ACU Cell Data 5 (Cells 128-159) | ACU -> ALL | Data (CAN FD) | 64 bytes */
	GRCAN_ACU_CELL_DATA_5 = 0x011,

	/** GR Inverter Status 1 | GR Inverter -> ALL | Primary | 6 bytes */
	GRCAN_GR_INV_STATUS_1 = 0x013,
	/** GR Inverter Status 2 | GR Inverter -> ALL | Primary | 6 bytes (1-byte reserved gaps) */
	GRCAN_GR_INV_STATUS_2 = 0x014,
	/** GR Inverter Status 3 | GR Inverter -> ALL | Primary | 2 bytes */
	GRCAN_GR_INV_STATUS_3 = 0x015,
	/** GR Inverter Config | ECU -> GR Inverter | Primary | 7 bytes */
	GRCAN_GR_INV_CONFIG = 0x016,
	/** GR Inverter Command | ECU -> GR Inverter | Primary | 8 bytes */
	GRCAN_GR_INV_CMD = 0x017,

	/** Dashpanel Status | Dash Panel -> ECU | Primary | 4 bytes */
	GRCAN_DASHPANEL_STATUS = 0x01A,
	/** Dashpanel Command | ECU -> Dash Panel | Primary | 3 bytes */
	GRCAN_DASHPANEL_CMD = 0x01B,
	/** Steering Wheel Status | Steering Wheel -> ECU | Primary | 2 bytes */
	GRCAN_STEERING_WHEEL_STATUS = 0x022,

	/** ECU Data | ECU -> ALL | Data (CAN FD) | 8 bytes */
	GRCAN_ECU_DATA = 0x02E,
	/** ECU Config | ECU -> ALL | Data (CAN FD) | 8 bytes */
	GRCAN_ECU_CONFIG = 0x02F,

	/** Suspension Data | Suspension 0/1 -> DEBUG | Data (CAN FD) | 6 bytes */
	GRCAN_SUSPENSION_DATA = 0x051,
	/** Inboard Data | Inboard 0/1/2/3 -> DEBUG | Data (CAN FD) | 5 bytes */
	GRCAN_INBOARD_DATA = 0x052,

	/** Accelerator Pedal Position | PSC -> ECU | Primary | 3 bytes */
	GRCAN_ACCELERATOR_PEDAL_POSITION = 0x060,
	/** Outboard Data | Outboard 0/1/2/3 -> ECU | Data (CAN FD) | 16 bytes */
	GRCAN_OUTBOARD_DATA = 0x061,
	/** GLVPD Command | ECU -> ALL | Primary | 2 bytes */
	GRCAN_GLVPD_CMD = 0x062,
	/** GLVPD Input Status | GLVPD 2 -> ECU | Primary | 3 bytes */
	GRCAN_GLVPD_INPUT_STATUS = 0x063,
	/** RTD Speaker Command | ECU -> RTD Speaker | Primary | 2 bytes */
	GRCAN_RTD_SPEAKER_CMD = 0x064,
	/** RTD Speaker Status | RTD Speaker -> ECU | Primary | 2 bytes */
	GRCAN_RTD_SPEAKER_STATUS = 0x065,
	/** GLVPD Rail Status 1 (eFuses 1-4) | GLVPD 1 -> DEBUG | Primary | 8 bytes */
	GRCAN_GLVPD_RAIL_STATUS_1 = 0x066,
	/** GLVPD Rail Status 2 (eFuses 5-8) | GLVPD 2 -> DEBUG | Primary | 8 bytes */
	GRCAN_GLVPD_RAIL_STATUS_2 = 0x067,
	/** GLVPD Rail Status 3 (eFuses 9-12) | GLVPD 3 -> DEBUG | Primary | 8 bytes */
	GRCAN_GLVPD_RAIL_STATUS_3 = 0x068,
	/** Radio Command | Steering Wheel -> Radio | Primary | 1 byte (PTT + centisecond timeout) */
	GRCAN_RADIO_CMD = 0x069,
	/** Radio Status | Radio -> Steering Wheel | Primary | 1 byte (PTT active + time on in 3*x sec) */
	GRCAN_RADIO_STATUS = 0x06A,

	/** Not a valid message. Keeps `GRCAN_MSG_ID` 16-bit wide under `-fshort-enums`. */
	GRCAN_UNUSED = 0xFFF,
} GRCAN_MSG_ID;

static_assert(GRCAN_UNUSED == 0xFFF, "GRCAN_UNUSED must remain 0xFFF so GRCAN_MSG_ID fits CubeCAN_Identifier.msg_id : 12");

#endif
