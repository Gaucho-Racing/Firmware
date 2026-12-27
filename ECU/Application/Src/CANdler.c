#include "CANdler.h"

#include <math.h>
#include <stdint.h>

#include "Buzzer.h"
#include "CubeCAN.h"
#include "GRCAN_BUS_ID.h"
#include "GRCAN_CUSTOM_ID.h"
#include "GRCAN_MSG_ID.h"
#include "GRCAN_NODE_ID.h"
#include "Logomatic.h"
#include "StateData.h"
#include "Unused.h"
#include "bitManipulations.h"

extern ECU_StateData stateLump;

#define WHEEL_RADIUS_INCHES 8.0f
#define WHEEL_CIRCUMFERENCE_INCHES (2.0f * (float)M_PI * WHEEL_RADIUS_INCHES)
#define WHEEL_RPM_TO_MPH_RATIO (WHEEL_CIRCUMFERENCE_INCHES / 63360.0f * 60.0f)
#define NUM_MOTOR_POLE_PAIRS 10
#define DRIVEN_SPROCKET_TEETH 51.0f
#define DRIVING_SPROCKET_TEETH 19.0f
#define GEAR_RATIO (51.0f / 19.0f)

void ReportBadMessageLength(GRCAN_BUS_ID bus_id, GRCAN_MSG_ID msg_id, GRCAN_NODE_ID sender_id)
{
	// TODO Ideally change some state data to note a bad message, ie if ACU
	// that can be a comms error
	LOGOMATIC_ERROR("Bad ECU CAN Rx length! Bus: %d, Msg: %X, Sender: %X\n", bus_id, msg_id, sender_id);
}

void ReportUnhandledMessage(GRCAN_BUS_ID bus_id, GRCAN_MSG_ID msg_id, GRCAN_NODE_ID sender_id)
{
	// Filtering likely needs to be adjusted if this is happening often
	UNUSED(bus_id);
	UNUSED(msg_id);
	UNUSED(sender_id);
	LOGOMATIC_ERROR("Unhandled ECU CAN Rx msg! Bus: %d, Msg: %X, Sender: %X\n", bus_id, msg_id, sender_id);
}

void ECU_CAN_MessageHandler(ECU_StateData *state_data, GRCAN_BUS_ID bus_id, GRCAN_MSG_ID msg_id, GRCAN_NODE_ID sender_id, const uint8_t *data, uint32_t data_length)
{
	switch (msg_id) {
		case GRCAN_REGEN_BUTTONS:
			if (data_length != sizeof(GRCAN_REGEN_BUTTONS_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			GRCAN_REGEN_BUTTONS_MSG *regen_buttons = (GRCAN_REGEN_BUTTONS_MSG *)data;

			static bool left_pressed_last = false;
			static bool right_pressed_last = false;

			bool left_pressed = regen_buttons->button_flags & 0x01;
			bool right_pressed = regen_buttons->button_flags & 0x02;

			if (left_pressed == left_pressed_last && right_pressed == right_pressed_last) {
				break;
			}

			if (left_pressed && right_pressed) {
				LOGOMATIC_INFO("Both regen buttons pressed, ignoring\n");
				buzzer_error_both();
			} else if (left_pressed && state_data->regen_ac_i_code > 0 && left_pressed != left_pressed_last) {
				state_data->regen_ac_i_code = (state_data->regen_ac_i_code - 1) % 9;
				LOGOMATIC_INFO("Regen AC I Code now at %d\n", state_data->regen_ac_i_code);

				if (state_data->regen_ac_i_code == 0) {
					buzzer_minpoint();
				} else if (state_data->regen_ac_i_code == 4) {
					buzzer_midpoint();
				} else {
					buzzer_downward();
				}
			} else if (left_pressed && left_pressed != left_pressed_last) {
				buzzer_error_min();
			} else if (right_pressed && state_data->regen_ac_i_code < 8 && right_pressed != right_pressed_last) {
				state_data->regen_ac_i_code = (state_data->regen_ac_i_code + 1) % 9;
				LOGOMATIC_INFO("Regen AC I Code now at %d\n", state_data->regen_ac_i_code);

				if (state_data->regen_ac_i_code == 8) {
					buzzer_maxpoint();
				} else if (state_data->regen_ac_i_code == 4) {
					buzzer_midpoint();
				} else {
					buzzer_upward();
				}
			} else if (right_pressed && right_pressed != right_pressed_last) {
				buzzer_error_max();
			}

			left_pressed_last = left_pressed;
			right_pressed_last = right_pressed;
			break;
		case GRCAN_DEBUG_2_0:
			if (data_length > 8) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			LOGOMATIC_INFO("Received from %02X on bus %d: %.*s\n", sender_id, bus_id, (int)data_length, data);
			break;

		case GRCAN_DEBUG_FD:
			if (data_length > 64) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			LOGOMATIC_ERROR("Received from %02X on bus %d: %.*s\n", sender_id, bus_id, (int)data_length, data);
			break;

		case GRCAN_PING:
			if (data_length != sizeof(GRCAN_PING_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			break;

		case GRCAN_ACU_STATUS_1:
			if (data_length != sizeof(GRCAN_ACU_STATUS_1_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_ACU_STATUS_1_MSG *acu_status_1 = (const GRCAN_ACU_STATUS_1_MSG *)data;
			state_data->tractivebattery_soc = acu_status_1->accumulator_soc;
			state_data->glv_soc = acu_status_1->glv_soc;
			state_data->ts_voltage = acu_status_1->ts_voltage * 0.1f;
			break;

		case GRCAN_ACU_STATUS_2:
			if (data_length != sizeof(GRCAN_ACU_STATUS_2_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_ACU_STATUS_2_MSG *acu_status_2 = (const GRCAN_ACU_STATUS_2_MSG *)data;
			state_data->max_cell_temp_c = acu_status_2->max_cell_temp * 0.25f;
			state_data->acu_error_warning_bits = acu_status_2->status_flags;
			// ACU does weird stuff
			state_data->ir_minus = GETBIT(acu_status_2->precharge_latch_flags, 4);
			state_data->ir_plus = GETBIT(acu_status_2->precharge_latch_flags, 5);
			state_data->acu_software_latch = GETBIT(acu_status_2->precharge_latch_flags, 6);
			state_data->glv_voltage_20V = acu_status_2->_20v_voltage * 0.1f;
			break;

		case GRCAN_INV_STATUS_1:
			if (data_length != sizeof(GRCAN_INV_STATUS_1_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_INV_STATUS_1_MSG *inv_status_1 = (const GRCAN_INV_STATUS_1_MSG *)data;

			int16_t motor_rpm = inv_status_1->motor_rpm - 32768;								 // Output motor eRPM map equation: x - 32768
			state_data->vehicle_speed_mph = (float)motor_rpm * WHEEL_RPM_TO_MPH_RATIO / (NUM_MOTOR_POLE_PAIRS * GEAR_RATIO); // Confirm this
			break;
		case GRCAN_INV_STATUS_3:
			if (data_length != sizeof(GRCAN_INV_STATUS_3_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_INV_STATUS_3_MSG *inv_status_3 = (const GRCAN_INV_STATUS_3_MSG *)data;
			state_data->inverter_fault_map = inv_status_3->fault_bits;
			break;
		case GRCAN_DASH_STATUS:
			if (data_length != sizeof(GRCAN_DASH_STATUS_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_DASH_STATUS_MSG *dash_data = (const GRCAN_DASH_STATUS_MSG *)data;

			LOGOMATIC_INFO("Dash button flags: TS Press %d | TS Hold %d | RTD Press %d | RTD Hold %d\n", dash_data->button_flags & 1, (dash_data->button_flags >> 2) & 1,
				       (dash_data->button_flags >> 1) & 1, (dash_data->button_flags >> 3) & 1);

			// LET IT BE KNOWN: these things are LSB FIRST, TODO: I'll get it right later
			if (state_data->ecu_state == GR_GLV_ON) {
				state_data->ts_active_button_press_interrupt = dash_data->button_flags & 1;
			} else {
				state_data->ts_active_button_press_interrupt = (dash_data->button_flags >> 2) & 1;
			}

			if (state_data->ecu_state == GR_GLV_ON) {
				state_data->rtd_button_press_interrupt = (dash_data->button_flags >> 1) & 1;
			} else if (state_data->ecu_state == GR_PRECHARGE_COMPLETE) {
				state_data->rtd_button_press_interrupt = (dash_data->button_flags >> 1) & 1;
			} else if (state_data->ecu_state == GR_DRIVE_ACTIVE) {
				state_data->rtd_button_press_interrupt = (dash_data->button_flags >> 3) & 1;
			}

			break;

		case GRCAN_ECU_CONFIG:
			if (data_length != sizeof(GRCAN_ECU_CONFIG_MSG)) {
				ReportBadMessageLength(bus_id, msg_id, sender_id);
				break;
			}
			const GRCAN_ECU_CONFIG_MSG *ecu_config = (const GRCAN_ECU_CONFIG_MSG *)data;
			// state_data->ping_timeout_delay_ms = ecu_config->ping_timeout_delay * 10;
			state_data->brake_f_min = ecu_config->brake_f_min * 25;
			state_data->brake_r_min = ecu_config->brake_r_min * 25;
			state_data->brake_bse_min = ecu_config->brake_bse_min * 25;
			state_data->apps_1_min = ecu_config->apps_1_min * 10;
			state_data->apps_2_min = ecu_config->apps_2_min * 10;
			state_data->apps_1_max = ecu_config->apps_1_max * 10;
			state_data->apps_2_max = ecu_config->apps_2_max * 10;
			// state_data->apps_deadzone = ecu_config->apps_deadzone / 25.5f;
			state_data->bms_min_thresh = ecu_config->bms_min_threshold / 20.0f;
			state_data->bms_max_thresh = ecu_config->bms_max_threshold / 20.0f;
			state_data->imd_min_thresh = ecu_config->imd_min_threshold / 20.0f;
			state_data->imd_max_thresh = ecu_config->imd_max_threshold / 20.0f;
			state_data->bspd_min_thresh = ecu_config->bspd_min_threshold / 20.0f;
			state_data->bspd_max_thresh = ecu_config->bspd_max_threshold / 20.0f;
			state_data->max_precharge_time_ms = ecu_config->max_precharge_time * 10;
			// state_data->regen_strength = ecu_config->regen_strength / 10.0f;
			// state_data->enable_regen = ecu_config->enable_regen;

			break;

		default:
			ReportUnhandledMessage(bus_id, msg_id, sender_id);
			break;
	}
}

void ECU_CAN_DTI_MessageHandler(ECU_StateData *state_data, uint32_t id, const uint8_t *data, uint32_t data_length)
{
	switch (id) {
		case DTI_DATA_1_CAN_ID:
			if (data_length != 8) {
				LOGOMATIC_ERROR("BAD DTI_DATA_1 CAN Rx length: %d\n", (int)data_length);
				break;
			}
			int32_t erpm = ((uint32_t)data[0] << 24) | ((uint32_t)data[1] << 16) | ((uint32_t)data[2] << 8) | ((uint32_t)data[3]);
			state_data->vehicle_speed_mph = (float)erpm * WHEEL_RPM_TO_MPH_RATIO / (NUM_MOTOR_POLE_PAIRS * GEAR_RATIO);
			break;

		default:
			// don't really gaf
			// ReportUnhandledMessage(GRCAN_BUS_PRIMARY, (GRCAN_MSG_ID)id, GRCAN_DTI_Inv);
			break;
	}
}

void CANdler_Callback(const CubeCAN_Config_Context *const context, const CubeCAN_Identifier *const identifier, const uint8_t *const data, const uint8_t size)
{

	if (context == NULL || identifier == NULL || data == NULL || size == 0) {
		LOGOMATIC_ERROR("CANdler_Callback: Invalid parameters received. context: %p, identifier: %p, data: %p, size: %u\n", (const void *)context, (const void *)identifier, (const void *)data,
				size);
		return;
	}

	const GRCAN_BUS_ID bus_id = context->busid_user_context;
	const GRCAN_NODE_ID sender_id = identifier->tx_node_id;
	const GRCAN_MSG_ID msg_id = identifier->msg_id;

	if (CANDLER_IS_DTI_ID(identifier->raw_id)) {
		ECU_CAN_DTI_MessageHandler(&stateLump, identifier->raw_id, data, size);
		return;
	}

	ECU_CAN_MessageHandler(&stateLump, bus_id, msg_id, sender_id, data, size);
}
