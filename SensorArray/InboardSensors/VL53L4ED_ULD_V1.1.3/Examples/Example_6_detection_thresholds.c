/**
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/***************************************/
/*  VL53L4ED ULD detection thresholds  */
/***************************************/
/*
* This example shows an example of detection thresholds. It initializes the
* VL53L4ED ULD, configure the sensor and starts a ranging to capture 200 frames.
* Note : Customer needs to implement function 'WaitForL4EDInterrupt()'.
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "vl53l4ed_api.h"

/* This function needs to be filled by the customer. It allows knowing when
 * the VL53L4ED interrupt is raised on GPIO1.
 */

extern int WaitForL4EDInterrupt(Dev_t dev);
extern volatile int IntCount;

/*
int WaitForL4EDInterrupt(uint16_t dev) {

	//Add your implementation here ...
	// UNUSED(pDev);

	return 0;
}
*/

int example6(void)
{

	/*********************************/
	/*   VL53L4ED ranging variables  */
	/*********************************/

	Dev_t 					dev;
	uint8_t 				status, loop, isReady;
	uint16_t 				sensor_id;
	VL53L4ED_ResultsData_t 		results;		/* results data from VL53L4ED */


	/*********************************/
	/*      Customer platform        */
	/*********************************/

	/* Default VL53L4ED I2C address */
	dev = 0x52;

	/* (Optional) Change I2C address */
	// status = VL53L4ED_SetI2CAddress(dev, 0x20);
	// dev = 0x20;


	/*********************************/
	/*   Power on sensor and init    */
	/*********************************/

	/* (Optional) Check if there is a VL53L4ED sensor connected */
	status = VL53L4ED_GetSensorId(dev, &sensor_id);
	if(status || (sensor_id != 0xecaa))
	{
		printf("VL53L4ED not detected at requested address\n");
		return status;
	}

	/* (Mandatory) Init VL53L4ED sensor */
	status = VL53L4ED_SensorInit(dev);
	if(status)
	{
		printf("VL53L4ED ULD Loading failed\n");
		return status;
	}

	printf("VL53L4ED ULD ready !\n");

	/*********************************/
	/*     Sensor configuration      */
	/*********************************/

	/* Program the sensor with InterMeasurement not equal to 0 (mandatory to use
	 * detection thresholds). For this example TimingBudget = 20ms and
	 * InterMeasurement = 50ms. */
	status = VL53L4ED_SetRangeTiming(dev, 20, 50);
	if(status)
	{
		printf("VL53L4ED_SetRangeTiming failed with status %u\n", status);
		return status;
	}


	/* Program detection threshold. With the following code, a hardware
	 * interrupt will be raised on GPIO1 when a valid distance is reported
	 * between 100mm and 300mm.
	 */

	status = VL53L4ED_SetDetectionThresholds(dev, 100, 300, 3);
	if(status)
	{
		printf("VL53L4ED_SetDetectionThresholds failed with status %u\n", status);
		return status;
	}


	/*********************************/
	/*         Ranging loop          */
	/*********************************/
	status = VL53L4ED_StartRanging(dev);

	loop = 0;
	while(loop < 200)
	{
		/* Wait for hardware interrupt raised on GPIO1 pin */
		isReady = WaitForL4EDInterrupt(dev);

		if(isReady)
		{
			/* (Mandatory) Clear HW interrupt to restart measurements */
			VL53L4ED_ClearInterrupt(dev);

			/* Read measured distance. RangeStatus = 0 means valid data */
			VL53L4ED_GetResult(dev, &results);
			printf("Status = %6u, Distance = %6u, Signal = %6u\n",
				 results.range_status,
				 results.distance_mm,
				 results.signal_per_spad_kcps);
			loop++;
		}

		/* Wait a few ms to avoid too high polling (function in platform
		 * file, not in API) */
		VL53L4ED_WaitMs(dev, 5);
	}

	status = VL53L4ED_StopRanging(dev);
	printf("End of ULD demo\n");
	return status;
}
