/**
 * @file GRCAN_NODE_ID.h
 * @brief Gaucho Racing GR27 CAN Node Identifier (GR ID) Definitions.
 *
 * Derived from `initcanspec27/nodes.md`.
 * Target toolchain: GNU C11 (`arm-none-eabi-gcc` on STM32, host `gcc` for HOOTL).
 *
 * GR27 29-bit extended CAN identifier wire layout (`CubeCAN_Identifier`):
 *   raw_id = ((uint32_t)tx_node_id << 20) | ((uint32_t)msg_id << 8) | rx_node_id
 *
 * Notes:
 * - `GRCAN_ECU` and `GRCAN_CCU` intentionally share GR ID `0x02` because they
 *   reside on disjoint buses (ECU: Primary + Data; CCU: Charging only).
 * - `GRCAN_ALL` moved from `0x00` (GR26) to `0xFF` (GR27). Keeping `0xFF` in
 *   this enum ensures `GRCAN_NODE_ID` spans `[0x00, 0xFF]` (8-bit unsigned) under
 *   `-fshort-enums` for `CubeCAN_Identifier`'s 8-bit `tx_node_id`/`rx_node_id`
 *   bitfields, and guarantees every GR27 frame has `raw_id >= 0x00100000` (zero
 *   collision with DTI HV-500 extended frames `0x00000016..0x00002416`).
 * - Vendor-supplied nodes listed as `N/A` in `initcanspec27/nodes.md` are
 *   intentionally omitted here; their CAN IDs live in `GRCAN_CUSTOM_ID.h`:
 *     * DTI Inverter  (Primary bus)  — DTI HV-500, CAN2 v2.3, Node ID `0x16`
 *     * Charger       (Charging bus) — Elcon / TC HK-LF-540-14 (J1939 SA `0xE5`)
 *     * Energy Meter  (Charging bus) — 2026 FSAE EV Energy Meter (11-bit Std IDs)
 *     * IMD           (Charging bus) — Bender ISOMETER iso175 (J1939 SA `0xF4`)
 *     * Central Node  (Primary bus)  — Inertial Sense IG-2-IMX-5 (`0x10000000..0x1000001A`)
 */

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
	/** Steering Wheel (Primary; reassigned from 0x22 in GR26). */
	GRCAN_STEERING_WHEEL = 0x06,
	/** Gaucho Racing Custom Inverter (Primary; reassigned from 0x08 in GR26). */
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

	/** Front Suspension Sensor Node 0 (Data; note 0x20 was DGPS in GR26). */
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

	/** Telemetry Control Module (Primary, Data; reassigned from 0x04 in GR26). */
	GRCAN_TCM = 0x30,

	/** Broadcast destination address — all nodes (Primary, Charging, Data). */
	GRCAN_ALL = 0xFF,
} GRCAN_NODE_ID;

_Static_assert(GRCAN_ALL == 0xFF, "GRCAN_ALL must be 0xFF per initcanspec27/nodes.md");

#endif /* GRCAN_NODE_ID_H */
