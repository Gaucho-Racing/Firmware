#include <stdbool.h>
#include <stdint.h>

#include "StateData.h"

#ifndef _STATE_UTILS_H_
#define _STATE_UTILS_H_

/// @brief Get the current time in milliseconds since system start
/// @return Current time in milliseconds
uint32_t MillisecondsSinceBoot(void);

// Constants
#define MAX_APPS_IMPLAUSIBLE_TIME_MS 100
#define APPS_OUT_OF_RANGE_MARGIN 0.10f
#define MAX_BUZZER_TIME_MS 1000

#define REGEN_MIN_SPEED_MPH 3.106856f // 5 KPH

#define MAX_FORWARD_CURRENT_AMPS 350.0f
#define MAX_REVERSE_CURRENT_AMPS 150.0f

#define MAX_DC_CURRENT_AMPS 327.67f
#define INV_CONFIG_PERIOD_MS 1000U

#define INV_CONFIG_MAX_AC_CURRENT_AMPS MAX_FORWARD_CURRENT_AMPS
#define INV_CONFIG_MAX_DC_CURRENT_AMPS 327.67f
#define INV_CONFIG_RPM_NO_LIMIT_RAW 0xFFFFu 	//check if raw or scaled no limit

#define REGEN_TABLE_SIZE 5
#define FORWARD_TABLE_SIZE 9

#define ECU_STATUS_MSG_PERIOD_MILLIS (1000)
#define TRACTIVE_SYSTEM_MAX_PERMITTED_DISCHARGE_TIME_MILLIS (5000)

// Rate Limiting Macro
#define PERIOD_100_HZ_MS 10u

typedef enum {
	SDC_OK,
	SDC_ONGOING_FAILURE,
	SDC_LATCHED_FAILURE
} SDC_Level;

static const uint16_t Forward_Max_Current_A[] = {50, 100, 200, 300, 325};
static const uint16_t Regen_Max_Current_A[] = {0, 15, 30, 45, 60, 75, 90, 105, 120};


// Checks stateData for critical errors
bool CriticalError(volatile const ECU_StateData *stateData);
SDC_Level bmsLevel(volatile const ECU_StateData *stateData);
SDC_Level imdLevel(volatile const ECU_StateData *stateData);
SDC_Level bspdLevel(volatile const ECU_StateData *stateData);
bool bmsFailure(volatile const ECU_StateData *stateData);
bool imdFailure(volatile const ECU_StateData *stateData);
bool bspdFailure(volatile const ECU_StateData *stateData);
bool APPS_BSE_Violation(volatile const ECU_StateData *stateData);
bool PressingBrake(volatile const ECU_StateData *stateData);
float CalcBrakePressure(volatile const ECU_StateData *stateData);
float CalcAccPedalTravel(volatile const ECU_StateData *stateData);
bool APPS_Plausible(volatile const ECU_StateData *stateData);
/* Disable inverter for both DTI and Custom */
void disable_inverter(const ECU_StateData *stateData);
void Send_VCP_APPS(const ECU_StateData *stateData, uint16_t apps1_raw, uint16_t apps2_raw);
// Return Max Current from Regen & Forward codes
uint16_t MaxCurrentFromCode(uint8_t i_code, const uint16_t *max_current_table, uint8_t table_length);
//GR Inverter
uint16_t Encode_GR_Inv_Current(float amps);
HAL_StatusTypeDef SendInverterConfig(const ECU_StateData *stateData);
float InverterDCCurrentLimit(const ECU_StateData *stateData);




#endif
