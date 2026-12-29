#include <stdbool.h>
#include <stdint.h>

#include "main.h"
#include "spi.h"
#include "ws2812spi.h"

#ifndef WS2812SPI_INTERNAL_H
#define WS2812SPI_INTERNAL_H

/// @brief Reset time in microseconds
#define WS2812SPI_RESET_TIME_US 300U

/// @brief Nominal SPI frequency used to size the reset tail for 3-bit encoding
#define WS2812SPI_SPI_FREQUENCY_3B_HZ 2400000U
/// @brief Nominal SPI frequency used to size the reset tail for 8-bit encoding
#define WS2812SPI_SPI_FREQUENCY_8B_HZ 6400000U

/// @brief Calculate the number of reset bytes required for a given SPI frequency
/// @param frequency_hz The SPI frequency in hertz
/// @return The number of reset bytes required
#define WS2812SPI_RESET_BYTES_FOR_FREQUENCY(frequency_hz) (((WS2812SPI_RESET_TIME_US * (frequency_hz)) + 7999999U) / 8000000U)

/// @brief Number of reset bytes for 3-bit encoding at its nominal SPI frequency
#define WS2812SPI_RESET_BYTES_3B WS2812SPI_RESET_BYTES_FOR_FREQUENCY(WS2812SPI_SPI_FREQUENCY_3B_HZ)
/// @brief Number of reset bytes for 8-bit encoding at its nominal SPI frequency
#define WS2812SPI_RESET_BYTES_8B WS2812SPI_RESET_BYTES_FOR_FREQUENCY(WS2812SPI_SPI_FREQUENCY_8B_HZ)

/// @brief Maximum number of reset bytes
#define WS2812SPI_MAX_RESET_BYTES ((WS2812SPI_MAX_SPI_BITS_PER_PIXEL == 3U) ? WS2812SPI_RESET_BYTES_3B : WS2812SPI_RESET_BYTES_8B)

/// @brief Maximum number of buffer bytes
#define WS2812SPI_MAX_BUFFER_BYTES (((((uint32_t)WS2812SPI_MAX_LEDS * 24U * WS2812SPI_MAX_SPI_BITS_PER_PIXEL) + 7U) / 8U) + WS2812SPI_MAX_RESET_BYTES)

/// @brief Private handle structure
typedef struct WS2812SPI_Private_Handle {
	/// @brief Encoded buffer for data to send
	uint8_t encoded_buffer[WS2812SPI_MAX_BUFFER_BYTES];
	/// @brief Pointer to the associated SPI handle
	SPI_HandleTypeDef *spi;
	/// @brief Copied configuration structure
	WS2812SPI_Config config;
	/// @brief Size of the encoded buffer in bytes
	uint16_t encoded_buffer_size;
	/// @brief Indicates if the handle is currently busy with a write operation
	volatile bool busy;
	/// @brief Indicates whether this handle slot is allocated
	bool started;
} WS2812SPI_Private_Handle;

/// @brief Array of private handles
extern WS2812SPI_Private_Handle ws2812spi_handles[WS2812SPI_MAX_INSTANCES];

#endif
