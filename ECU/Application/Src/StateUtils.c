#include "StateUtils.h"

#include <inttypes.h>
#include <math.h>
#include <stdbool.h>

#include "CANutils.h"
#include "GRCAN_MSG_DATA.h"
#include "GRCAN_MSG_ID.h"
#include "GRCAN_NODE_ID.h"
#include "Logomatic.h"
#include "StateData.h"
#include "stm32g4xx_hal.h"
// #include "vcp.h"

/**
 * @brief Delay after startup to allow IMD sense to stabilize before considering IMD sense failures valid
 *
 * This is necessary because the IMD sense can read as a failure during the initial stabilization period after startup,
 * which could lead to false critical error detections and unnecessary tractive system discharges or red car violations.
 * By ignoring IMD sense failures for the first IMD_SENSE_FAILURE_DELAY_MS milliseconds after boot, we allow the sensor
 * to stabilize and provide accurate readings before it can trigger a failure condition.
 *
 * @note The specific duration should be determined before entering a controlled environment, such as competition, to
 * avoid triggering a red car violation due to a false critical error detection on startup.
 */
#define IMD_SENSE_FAILURE_DELAY_MS 5000

uint32_t MillisecondsSinceBoot(void)
{
	// For some reason, GetTickFreq returns period in milliseconds instead of frequency
	// See https://community.st.com/t5/stm32-mcus-embedded-software/name-amp-description-of-hal-gettickfreq-misleading/td-p/242457
	return HAL_GetTick() * HAL_GetTickFreq();
}

bool CriticalError(volatile const ECU_StateData *stateData)
{
	bool problem = false;
	problem |= stateData->max_cell_temp_c > CRITICAL_MAX_CELL_TEMP_C;
	problem |= stateData->ts_voltage > CRITICAL_TS_VOLTAGE;
	// problem |= !stateData->acu_software_latch; // No
	problem |= stateData->ir_plus && !stateData->ir_minus;
	problem |= !stateData->ir_plus && (stateData->ecu_state == GR_PRECHARGE_COMPLETE || stateData->ecu_state == GR_DRIVE_ACTIVE);  // ensured pre charge is complete via ir+ latch
	problem |= !stateData->ir_minus && (stateData->ecu_state == GR_PRECHARGE_COMPLETE || stateData->ecu_state == GR_DRIVE_ACTIVE); // ensures precharge has begun with ir- latch
	problem |= imdFailure(stateData);
	problem |= bmsFailure(stateData);
	problem |= bspdFailure(stateData);
	problem |= stateData->inverter_fault_map != 0;
	if (problem) {
		LOGOMATIC_CRITICAL("Critical Error Detected in State %d | %f C | %f V | ACU SW %d | IR+ %d | IR- %d | IMD %d | BMS %d | BSPD %d\n", stateData->ecu_state,
				   (double)stateData->max_cell_temp_c, (double)stateData->ts_voltage, stateData->acu_software_latch, stateData->ir_plus, stateData->ir_minus, imdFailure(stateData),
				   bmsFailure(stateData), bspdFailure(stateData));
		// LL_GPIO_ResetOutputPin(SOFTWARE_OK_CONTROL_GPIO_Port, SOFTWARE_OK_CONTROL_Pin);
	}

	return problem;
}

SDC_Level bmsLevel(volatile const ECU_StateData *stateData)
{
	// TODO: DYNAMIC LOGIC HERE
	if (stateData->bms_sense < stateData->bms_min_thresh) {
		return SDC_ONGOING_FAILURE;
	} else if (stateData->bms_sense > stateData->bms_max_thresh) {
		return SDC_LATCHED_FAILURE;
	}

	return SDC_OK;
}

SDC_Level imdLevel(volatile const ECU_StateData *stateData)
{
	// TODO: DYNAMIC LOGIC HERE
	if (stateData->imd_sense < stateData->imd_min_thresh) {
		return SDC_ONGOING_FAILURE;
	} else if (stateData->imd_sense > stateData->imd_max_thresh) {
		return SDC_LATCHED_FAILURE;
	}

	return SDC_OK;
}

SDC_Level bspdLevel(volatile const ECU_StateData *stateData)
{
	if (stateData->bspd_sense < stateData->bspd_min_thresh) {
		return SDC_ONGOING_FAILURE;
	} else if (stateData->bspd_sense > stateData->bspd_max_thresh) {
		return SDC_LATCHED_FAILURE;
	}

	return SDC_OK;
}

bool bmsFailure(volatile const ECU_StateData *stateData)
{
	SDC_Level level = bmsLevel(stateData);
	return level == SDC_ONGOING_FAILURE || level == SDC_LATCHED_FAILURE;
}

bool imdFailure(volatile const ECU_StateData *stateData)
{
	if (MillisecondsSinceBoot() < IMD_SENSE_FAILURE_DELAY_MS) {
		// Ignore IMD sense failures to allow sensor to stabilize after startup
		// See https://discord.com/channels/756738476887638107/1254635893306953769/1498219532224041021 for more details
		return false;
	}

	SDC_Level level = imdLevel(stateData);
	return level == SDC_ONGOING_FAILURE || level == SDC_LATCHED_FAILURE;
}

bool bspdFailure(volatile const ECU_StateData *stateData)
{
#ifdef PLAN_C
	return false;
#endif
	SDC_Level level = bspdLevel(stateData);
	return level == SDC_ONGOING_FAILURE || level == SDC_LATCHED_FAILURE;
}

bool APPS_BSE_Violation(volatile const ECU_StateData *stateData)
{
#ifdef PLAN_C
	return false;
#endif

	return PressingBrake(stateData) && CalcAccPedalTravel(stateData) > APPS_BSE_CUT_TRAVEL;
}

bool PressingBrake(volatile const ECU_StateData *stateData)
{
#ifdef PLAN_C
	if (stateData->ecu_state < GR_DRIVE_ACTIVE) {
		return true;
	} else {
		return false;
	}
#endif

	return stateData->bse_signal > stateData->brake_bse_min;
}

float CalcBrakePressure(volatile const ECU_StateData *stateData)
{
#ifdef PLAN_C
	return 0;
#endif

	return ((float)stateData->bse_signal - 654.09f) * 5000.0f / 2614.73f;
}

float CalcAccPedalTravel(volatile const ECU_StateData *stateData)
{
	float appspos1 = (stateData->APPS1_Signal - stateData->apps_1_min) / (float)(stateData->apps_1_max - stateData->apps_1_min);
	float appspos2 = (stateData->APPS2_Signal - stateData->apps_2_min) / (float)(stateData->apps_2_max - stateData->apps_2_min);

	return fminf(fmaxf((appspos1 + appspos2) / 2.0f, 0.0f), 1.0f);
}

// APPS implausibility check (within 10% travel)
bool APPS_Plausible(volatile const ECU_StateData *stateData)
{
	float appspos1 = (stateData->APPS1_Signal - stateData->apps_1_min) / (float)(stateData->apps_1_max - stateData->apps_1_min);
	float appspos2 = (stateData->APPS2_Signal - stateData->apps_2_min) / (float)(stateData->apps_2_max - stateData->apps_2_min);

	const float low = -APPS_OUT_OF_RANGE_MARGIN;
	const float high = 1.0f + APPS_OUT_OF_RANGE_MARGIN;
	if (appspos1 < low || appspos2 > high || appspos2 < low || appspos1 > high) {
		return false;
	}

	float error = fabsf(appspos1 - appspos2);

	return error < 0.1f;
}

void disable_inverter(const ECU_StateData *stateData)
{
	GRCAN_INV_CMD_MSG inverter_msg = {.drive_enable = 0, .field_weakening = 0, .rpm_limit = 0, .set_ac_current = 32768, .set_dc_current = 32768};
	CubeCAN_Send(stateData->primary_can, GRCAN_GR_Inv, GRCAN_INV_CMD, &inverter_msg, sizeof(inverter_msg));
	ECU_CAN_Send_DTI(DTI_CONTROL_12_CAN_ID, &inverter_msg.drive_enable, 1);
}

void Send_VCP_APPS(const ECU_StateData *stateData, uint16_t apps1_raw, uint16_t apps2_raw)
{
#define SIZE 64
	static char buf[SIZE];
	snprintf(buf, SIZE, "%" PRIu32 " A1 %d A2 %d A1R %d A2R %d\n", MillisecondsSinceBoot(), stateData->APPS1_Signal, stateData->APPS2_Signal, apps1_raw, apps2_raw);
	// VCP_Send(buf, strlen(buf));
}

uint16_t MaxCurrentFromCode(uint8_t i_code, const uint16_t *max_current_table, uint8_t table_length)
{
	if (i_code >= table_length) {
		LOGOMATIC_ERROR("Invalid current code: %d, Defaulting to 0 A.\n", i_code);
		return 0;
	}

	return max_current_table[i_code];
}

// GR_Inverter
uint16_t Encode_GR_Inv_Current(float amps)
{
	amps = fminf(fmaxf(amps, -327.68f), 327.26f);
	return (uint16_t)lroundf(amps * 100.0f + 32768.0f);
}

HAL_StatusTypeDef SendInverterConfig(const ECU_StateData *stateData)
{
	GRCAN_INV_CONFIG_MSG config = {.max_ac_current = Encode_GR_Inv_Current(INV_CONFIG_MAX_AC_CURRENT_AMPS),
				       .max_dc_current = Encode_GR_Inv_Current(INV_CONFIG_MAX_DC_CURRENT_AMPS),
				       .absolute_max_rpm_limit = INV_CONFIG_RPM_NO_LIMIT_RAW,
				       .motor_direction = 0};

	return CubeCAN_Send(stateData->primary_can, GRCAN_GR_Inv, GRCAN_INV_CONFIG, &config, sizeof(config));
}

float InverterDCCurrentLimit(const ECU_StateData *stateData)
{
	if (stateData->ts_voltage < SAFE_VOLTAGE_LIMIT) {
		return 0.0f;
	}

	float limit = (float)stateData->max_power_to_use_kw * 1000.0f / stateData->ts_voltage;

	return fminf(limit, INV_CONFIG_MAX_DC_CURRENT_AMPS);
}
