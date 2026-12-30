#include <assert.h>
#include <stddef.h>
#include <string.h>

#include "CubeCAN.h"
#include "cubecan_test_hal.h"

int main(void)
{
	FDCAN_HandleTypeDef can = {.Init = {.FrameFormat = FDCAN_FRAME_CLASSIC}};
	CubeCAN_Config config = {.context.busid_user_context = 0U, .rx_callback = NULL, .sending_node_id = GRCAN_Debugger};
	const uint8_t payload = 0x5AU;

	CubeCAN_TestHal_Reset();
	CubeCAN_Handle *handle = CubeCAN_Entrance(&can, &config);
	assert(handle != NULL && "CAN entrance should return a handle");

	assert(CubeCAN_Send(handle, GRCAN_CCU, GRCAN_PING, &payload, 1U) == HAL_OK && "Non-null, non-zero payload should queue");
	CubeCAN_TestHal_AdvanceTick();
	CubeCAN_Tick();
	assert(cubecan_test_hal.tx_count == 1U && "Non-null, non-zero payload should transmit");
	assert(cubecan_test_hal.tx_headers[0].DataLength == FDCAN_DLC_BYTES_1 && "Non-null, non-zero payload should use DLC 1");
	assert(cubecan_test_hal.tx_data[0][0] == payload && "Non-null, non-zero payload should be preserved");

	assert(CubeCAN_Send(handle, GRCAN_CCU, GRCAN_PING, &payload, 0U) == HAL_OK && "Non-null, zero-length payload should queue");
	CubeCAN_TestHal_AdvanceTick();
	CubeCAN_Tick();
	assert(cubecan_test_hal.tx_count == 2U && "Non-null, zero-length payload should transmit");
	assert(cubecan_test_hal.tx_headers[1].DataLength == FDCAN_DLC_BYTES_0 && "Non-null, zero-length payload should use DLC 0");

	assert(CubeCAN_Send(handle, GRCAN_CCU, GRCAN_PING, NULL, 1U) == HAL_ERROR && "Null, non-zero payload should fail");
	CubeCAN_TestHal_AdvanceTick();
	CubeCAN_Tick();
	assert(cubecan_test_hal.tx_count == 2U && "Rejected null payload should not transmit");

	assert(CubeCAN_Send(handle, GRCAN_CCU, GRCAN_PING, NULL, 0U) == HAL_OK && "Null, zero-length payload should queue");
	CubeCAN_TestHal_AdvanceTick();
	CubeCAN_Tick();
	assert(cubecan_test_hal.tx_count == 3U && "Null, zero-length payload should transmit");
	assert(cubecan_test_hal.tx_headers[2].DataLength == FDCAN_DLC_BYTES_0 && "Null, zero-length payload should use DLC 0");

	assert(CubeCAN_Exit(handle) == HAL_OK && "CAN exit should succeed");
	return 0;
}
