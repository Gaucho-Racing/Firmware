#include <stdint.h>
#include <string.h>

#include "Logomatic.h"
#include "PrivateInc/internal.h"
#include "main.h"
#include "spi.h"
#include "ws2812spi.h"

WS2812SPI_Handle *WS2812SPI_Entrance(SPI_HandleTypeDef *const hspi, const WS2812SPI_Config *const config)
{
	if (hspi == NULL) {
		LOGOMATIC_ERROR("WS2812SPI: SPI handle is NULL");
		return NULL;
	}

	if (hspi->State != HAL_SPI_STATE_READY) {
		LOGOMATIC_ERROR("WS2812SPI_Entrance: SPI must be initialized and ready");
		return NULL;
	}

	if (hspi->Init.Mode != SPI_MODE_MASTER ||
		hspi->Init.DataSize != SPI_DATASIZE_8BIT ||
		hspi->Init.FirstBit != SPI_FIRSTBIT_MSB) {
		LOGOMATIC_ERROR("WS2812SPI_Entrance: SPI must be master, 8-bit, and MSB first");
		return NULL;
	}

	if (config == NULL) {
		LOGOMATIC_ERROR("WS2812SPI: Config is NULL");
		return NULL;
	}

	if (config->led_count == 0U || config->led_count > WS2812SPI_MAX_LEDS) {
		LOGOMATIC_ERROR("WS2812SPI_Entrance: led_count is out of range");
		return NULL;
	}

	if (config->spi_bits_per_pixel != 3U && config->spi_bits_per_pixel != 8U) {
		LOGOMATIC_ERROR("WS2812SPI_Entrance: SPI bits per pixel must be 3 or 8");
		return NULL;
	}

	if (config->spi_bits_per_pixel > WS2812SPI_MAX_SPI_BITS_PER_PIXEL) {
		LOGOMATIC_ERROR("WS2812SPI_Entrance: SPI bits per pixel exceeds configured maximum");
		return NULL;
	}

	for (uint32_t i = 0U; i < WS2812SPI_MAX_INSTANCES; ++i) {
		if (ws2812spi_handles[i].spi == hspi) {
			LOGOMATIC_ERROR("WS2812SPI_Entrance: SPI handle is already initialized");
			return NULL;
		}
	}

	for (uint32_t i = 0U; i < WS2812SPI_MAX_INSTANCES; ++i) {
		if (!ws2812spi_handles[i].started) {
			memset(&ws2812spi_handles[i], 0, sizeof(ws2812spi_handles[i]));
			ws2812spi_handles[i].spi = hspi;
			ws2812spi_handles[i].config = *config;
			ws2812spi_handles[i].started = true;
			return &ws2812spi_handles[i];
		}
	}

	LOGOMATIC_ERROR("WS2812SPI_Entrance: no free handle slots");
	return NULL;
}

HAL_StatusTypeDef WS2812SPI_Exit(WS2812SPI_Handle *const handle)
{
	WS2812SPI_Private_Handle *private_handle = (WS2812SPI_Private_Handle *)handle;

	if (private_handle == NULL || private_handle->started == false) {
		LOGOMATIC_ERROR("WS2812SPI_Exit: invalid handle");
		return HAL_ERROR;
	}

	if (private_handle->busy) {
		return HAL_BUSY;
	}

	memset(private_handle, 0, sizeof(*private_handle));
	return HAL_OK;
}
