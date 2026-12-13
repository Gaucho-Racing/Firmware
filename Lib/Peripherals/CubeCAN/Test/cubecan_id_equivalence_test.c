#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#include "CubeCAN.h"
#include "cubecan_test_hal.h"

static uint32_t construct_id(uint8_t tx_node_id, uint16_t message_id, uint8_t dest_node_id)
{
	return (((uint32_t)(0xFFU & tx_node_id)) << 20U) | (((uint32_t)(0xFFFU & message_id)) << 8U) | ((uint32_t)(0xFFU & dest_node_id));
}

int main(void)
{
	const uint16_t test_msg_ids[] = {0x000U, 0x01U, 0x222U, 0x7FFU, 0xFFFU};
	const uint8_t test_rx_nodes[] = {0xFEU, 0xDCU, 0xBAU, 0x98U, 0x76U, 0x54U, 0x32U, 0x10U, 0x00U, 0xFFU};
	const uint8_t test_tx_nodes[] = {0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDEU, 0xF0U, 0x00U, 0xFFU};

	for (size_t i = 0U; i < (sizeof(test_msg_ids) / sizeof(test_msg_ids[0])); ++i) {
		for (size_t j = 0U; j < (sizeof(test_rx_nodes) / sizeof(test_rx_nodes[0])); ++j) {
			for (size_t k = 0U; k < (sizeof(test_tx_nodes) / sizeof(test_tx_nodes[0])); ++k) {
				const uint16_t msg_id = test_msg_ids[i];
				const uint8_t rx_node = test_rx_nodes[j];
				const uint8_t tx_node = test_tx_nodes[k];

				const uint32_t raw_id = construct_id(tx_node, msg_id, rx_node);
				const CubeCAN_Identifier cubecan_id = {
				    .tx_node_id = (GRCAN_NODE_ID)tx_node,
				    .msg_id = (GRCAN_MSG_ID)msg_id,
				    .rx_node_id = (GRCAN_NODE_ID)rx_node,
				};

				assert(raw_id == cubecan_id.raw_id && "ID and CubeCAN_Identifier raw_id must match exactly");
				assert((raw_id & 0x0FFFFFFFU) == (cubecan_id.raw_id & 0x0FFFFFFFU) && "Lower 28 bits must match identically");
				assert((raw_id >> 28U) == 0U && "Upper 4 bits (bits 31..28) must be zero");

				const CubeCAN_Identifier decoded = {.raw_id = raw_id};
				assert(decoded.tx_node_id == tx_node && "Decoded tx_node_id must preserve 8-bit sourceNode");
				assert(decoded.msg_id == msg_id && "Decoded msg_id must preserve 12-bit messageID");
				assert(decoded.rx_node_id == rx_node && "Decoded rx_node_id must preserve 8-bit destNode");
			}
		}
	}

	FDCAN_HandleTypeDef can = {.Init = {.FrameFormat = FDCAN_FRAME_CLASSIC}};
	CubeCAN_Config config = {
	    .context.busid_user_context = 0U,
	    .rx_callback = NULL,
	    .sending_node_id = (GRCAN_NODE_ID)0xFEU,
	};

	CubeCAN_TestHal_Reset();
	CubeCAN_Handle *handle = CubeCAN_Entrance(&can, &config);
	assert(handle != NULL && "Entrance should return a valid handle");

	uint8_t payload = 0x5AU;
	const GRCAN_NODE_ID sample_dest = (GRCAN_NODE_ID)0x33U;
	const GRCAN_MSG_ID sample_msg = (GRCAN_MSG_ID)0x222U;

	assert(CubeCAN_Send(handle, sample_dest, sample_msg, &payload, sizeof(payload)) == HAL_OK && "CubeCAN_Send should queue message");
	CubeCAN_Tick();

	assert(cubecan_test_hal.tx_count == 1U && "Tick should transmit one frame");
	const uint32_t expected_id = construct_id((uint8_t)0xFEU, (uint16_t)sample_msg, (uint8_t)sample_dest);
	assert(cubecan_test_hal.tx_headers[0].Identifier == expected_id && "Transmitted FDCAN Identifier must match CAN_Send ID");
	assert(expected_id == 0x0FE22233U && "Expected ID must match known value");

	assert(CubeCAN_Exit(handle) == HAL_OK && "Exit should clean up cleanly");
	return 0;
}
