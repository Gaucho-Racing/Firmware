/**
 * @file GRCAN_BUS_ID.h
 * @brief Gaucho Racing GR27 CAN Bus Identifier Definitions.
 *
 * Derived from `initcanspec27/bus.md` and authoritative GR27 resolutions.
 *
 * Target toolchain: GNU C11 (`arm-none-eabi-gcc` on STM32, host `gcc` for HOOTL).
 *
 * Bus electrical / protocol summary (`initcanspec27/bus.md`):
 * - Bus 0 (Testing):  Any protocol, any bitrate, any sample point.
 * - Bus 1 (Primary):  CAN 2.0B, 1 Mbps arbitration / 1 Mbps data, 75% / 75% SP.
 * - Bus 2 (Data):     CAN FD (FEFF), 1 Mbps arb @ 75% SP, 8 Mbps data @ 80% SP.
 * - Bus 3 (Charging): CAN 2.0B (spec lists 1 Mbps @ 75% SP; note hardware on Bus 3
 *                     such as FSAE EM / Elcon / iso175 runs at 500 kbps — does not
 *                     affect bus ID enum values).
 */

#ifndef GRCAN_BUS_ID_H
#define GRCAN_BUS_ID_H

/**
 * @brief Logical GR27 CAN bus identifiers.
 */
typedef enum {
	/** Testing / bench bus (any protocol, bitrate, and sample point). */
	GRCAN_BUS_TESTING = 0,
	/** Primary vehicle control bus (CAN 2.0B, 1 Mbps, 75% SP). */
	GRCAN_BUS_PRIMARY = 1,
	/** High-bandwidth sensor & telemetry bus (CAN FD / FEFF, 1 Mbps arb / 8 Mbps data). */
	GRCAN_BUS_DATA = 2,
	/** Charging & accumulator safety bus (CAN 2.0B). */
	GRCAN_BUS_CHARGING = 3,
	/** Legacy GR26 compatibility alias for @ref GRCAN_BUS_CHARGING. */
	GRCAN_BUS_CHARGER = 3,
} GRCAN_BUS_ID;

_Static_assert(sizeof(GRCAN_BUS_ID) <= sizeof(void *),
	       "GRCAN_BUS_ID must fit within a pointer for CubeCAN_Config_Context");

#endif /* GRCAN_BUS_ID_H */
