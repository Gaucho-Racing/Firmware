#include "platform.h"
#include "VL53L4ED_api.h"
#include "Logomatic.h"
// #include "VL53L4ED_calibration.h"

Dev_t dev = 0x52; // Default VL53L4ED address
VL53L4ED_ResultsData_t result;

uint32_t initToFSensor(void){
  VL53L4ED_Error err = VL53L4ED_SensorInit(dev);
  if(err){
    LOGOMATIC_ERROR("VL53L4ED ULD Loading failed\n");
    return err;
  }
  return 0;
}

void startToFSensor(void){
  VL53L4ED_StartRanging(dev);
}

void itToFSensor(void){
  VL53L4ED_GetResult(dev, &result);
  VL53L4ED_ClearInterrupt(dev);
}
