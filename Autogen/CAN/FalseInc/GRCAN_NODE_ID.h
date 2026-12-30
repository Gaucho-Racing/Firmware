#include <assert.h>

#include "FalseInc_Disclaimer.h"

#ifndef GRCAN_NODE_ID_H
#define GRCAN_NODE_ID_H

/**
 * @brief GR27 8-bit network node addresses (GR IDs).
 */
typedef enum {
	/** Debug / diagnostic interface (Primary, Charging, Data). */
	GRCAN_DEBUG = 0x01,
	/** Electronic Control Unit (Primary, Data). */
	GRCAN_ECU = 0x02,
	/** Charge Control Unit (Charging only; shares 0x02 with ECU on separate bus). */
	GRCAN_CCU = 0x02,
	/** Accumulator Control Unit / BMS (Primary, Charging, Data). */
	GRCAN_ACU = 0x03,
	/** Pedal Sensor Controller / APPS (Primary). */
	GRCAN_PSC = 0x04,
	/** Dash Panel (Primary). */
	GRCAN_DASH_PANEL = 0x05,
	/** Steering Wheel (Primary). */
	GRCAN_STEERING_WHEEL = 0x06,
	/** Gaucho Racing Custom Inverter (Primary). */
	GRCAN_GR_INVERTER = 0x07,

	/** GLV Power Distribution MCU 1 — eFuses 1-4 (Primary). */
	GRCAN_GLVPD_1 = 0x10,
	/** GLV Power Distribution MCU 2 — eFuses 5-8 & GLV input sense (Primary). */
	GRCAN_GLVPD_2 = 0x11,
	/** GLV Power Distribution MCU 3 — eFuses 9-12 (Primary). */
	GRCAN_GLVPD_3 = 0x12,

	/** Ready-to-Drive Speaker (Primary). */
	GRCAN_RTD_SPEAKER = 0x18,
	/** Driver Radio Interface (Primary). */
	GRCAN_RADIO = 0x19,

	/** Cooling Fan Controller 0 (Primary; cooling messages TBD). */
	GRCAN_FAN_CONTROLLER_0 = 0x1D,
	/** Cooling Fan Controller 1 (Primary; cooling messages TBD). */
	GRCAN_FAN_CONTROLLER_1 = 0x1E,
	/** Cooling Fan Controller 2 (Primary; cooling messages TBD). */
	GRCAN_FAN_CONTROLLER_2 = 0x1F,

	/** Front Suspension Sensor Node 0 (Data). */
	GRCAN_SUSPENSION_NODE_0_F = 0x20,
	/** Rear Suspension Sensor Node 1 (Data). */
	GRCAN_SUSPENSION_NODE_1_R = 0x21,

	/** Front-Left Inboard ToF Sensor Node 0 (Data). */
	GRCAN_INBOARD_NODE_0_FL = 0x26,
	/** Front-Right Inboard ToF Sensor Node 1 (Data). */
	GRCAN_INBOARD_NODE_1_FR = 0x27,
	/** Rear-Left Inboard ToF Sensor Node 2 (Data). */
	GRCAN_INBOARD_NODE_2_RL = 0x28,
	/** Rear-Right Inboard ToF Sensor Node 3 (Data). */
	GRCAN_INBOARD_NODE_3_RR = 0x29,

	/** Front-Left Outboard IMU & Wheel Speed Node 0 (Data). */
	GRCAN_OUTBOARD_NODE_0_FL = 0x2C,
	/** Front-Right Outboard IMU & Wheel Speed Node 1 (Data). */
	GRCAN_OUTBOARD_NODE_1_FR = 0x2D,
	/** Rear-Left Outboard IMU & Wheel Speed Node 2 (Data). */
	GRCAN_OUTBOARD_NODE_2_RL = 0x2E,
	/** Rear-Right Outboard IMU & Wheel Speed Node 3 (Data). */
	GRCAN_OUTBOARD_NODE_3_RR = 0x2F,

	/** Telemetry Control Module (Primary, Data). */
	GRCAN_TCM = 0x30,

	/** Broadcast destination address — all nodes (Primary, Charging, Data). */
	GRCAN_ALL = 0xFF,
} GRCAN_NODE_ID;

static_assert(GRCAN_ALL == 0xFF, "GRCAN_ALL must be 0xFF per initcanspec27/nodes.md");

#endif
