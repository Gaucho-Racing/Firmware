#include <assert.h>

#include "FalseInc_Disclaimer.h"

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
} GRCAN_BUS_ID;

static_assert(sizeof(GRCAN_BUS_ID) <= sizeof(void *), "GRCAN_BUS_ID must fit within a pointer for CubeCAN_Config_Context");

#endif
