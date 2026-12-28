#include <stdint.h>

#include "main.h"
#include "spi.h"

#ifndef WS2812SPI_H
#define WS2812SPI_H

/**
 * @brief Handle for one WS2812 LED string
 */
typedef struct WS2812SPI_Private_Handle WS2812SPI_Handle;

/**
 * @brief Color structure for the WS2812SPI peripheral
 * @details Defines colors in RGB format.
 */
typedef struct {
	/// @brief Red component of the color.
	uint8_t red;
	/// @brief Green component of the color.
	uint8_t green;
	/// @brief Blue component of the color.
	uint8_t blue;
} WS2812SPI_Color;

/**
 * @brief Configuration structure for the WS2812SPI peripheral
 * @details Defines the string length and SPI bits used to encode each WS2812 data bit
 */
typedef struct {
	/// @brief Number of LEDs for the WS2812SPI peripheral to control
	uint16_t led_count;
	/// @brief Number of SPI bits used to encode each WS2812 data bit (3 or 8)
	uint8_t spi_bits_per_pixel;
} WS2812SPI_Config;

/// @brief Predefined red color for the NeoPixel
#define WS2812SPI_COLOR_RED ((WS2812SPI_Color){.red = 255, .green = 0, .blue = 0})
/// @brief Predefined green color for the NeoPixel
#define WS2812SPI_COLOR_GREEN ((WS2812SPI_Color){.red = 0, .green = 255, .blue = 0})
/// @brief Predefined blue color for the NeoPixel
#define WS2812SPI_COLOR_BLUE ((WS2812SPI_Color){.red = 0, .green = 0, .blue = 255})
/// @brief Predefined white color for the NeoPixel
#define WS2812SPI_COLOR_WHITE ((WS2812SPI_Color){.red = 255, .green = 255, .blue = 255})
/// @brief Predefined black/off color for the NeoPixel
#define WS2812SPI_COLOR_BLACK ((WS2812SPI_Color){.red = 0, .green = 0, .blue = 0})

/**
 * @brief Create a handle for a WS2812 LED string
 * @details Call after initializing the SPI peripheral
 * @param hspi Pointer to the SPI handle
 * @param config Pointer to the configuration structure
 * @return Pointer to the initialized WS2812SPI handle, or NULL if initialization fails
 */
WS2812SPI_Handle *WS2812SPI_Entrance(SPI_HandleTypeDef *const hspi, const WS2812SPI_Config *const config);

/**
 * @brief Release a WS2812SPI handle
 * @details Does not deinitialize the SPI peripheral.
 * @param handle Pointer to the WS2812SPI handle
 * @return HAL_StatusTypeDef indicating the result of the operation
 */
HAL_StatusTypeDef WS2812SPI_Exit(WS2812SPI_Handle *const handle);

/**
 * @brief Write colors to the WS2812SPI peripheral
 * @param handle Pointer to the WS2812SPI handle
 * @param colors Pointer to the array of colors to write
 * @param led_count Number of leading LEDs to transmit; colors must contain at least this many entries
 * @return HAL_StatusTypeDef indicating the result of the operation
 */
HAL_StatusTypeDef WS2812SPI_Write(WS2812SPI_Handle *const handle, const WS2812SPI_Color *const colors, const uint16_t led_count);

#ifndef WS2812SPI_MAX_LEDS
#pragma warning "WS2812SPI_MAX_LEDS is not defined. Please define it in `main.h` to the maximum number of LEDs available on your MCU"
#define WS2812SPI_MAX_LEDS 32U
#endif

#ifndef WS2812SPI_MAX_SPI_BITS_PER_PIXEL
#pragma warning "WS2812SPI_MAX_SPI_BITS_PER_PIXEL is not defined. Please define it in `main.h` to use less than the maximum number of SPI bits per pixel available on your MCU"
#define WS2812SPI_MAX_SPI_BITS_PER_PIXEL 8U
#endif

#ifndef WS2812SPI_AVAILABLE_SPI_INSTANCES
#if defined(SPI1) && defined(SPI2) && defined(SPI3) && defined(SPI4) && defined(SPI5) && defined(SPI6)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 6U
#elif defined(SPI1) && defined(SPI2) && defined(SPI3) && defined(SPI4) && defined(SPI5)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 5U
#elif defined(SPI1) && defined(SPI2) && defined(SPI3) && defined(SPI4)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 4U
#elif defined(SPI1) && defined(SPI2) && defined(SPI3)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 3U
#elif defined(SPI1) && defined(SPI2)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 2U
#elif defined(SPI1)
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 1U
#else
#define WS2812SPI_AVAILABLE_SPI_INSTANCES 0U
#endif
#endif

#ifndef WS2812SPI_MAX_INSTANCES
#pragma warning "WS2812SPI_MAX_INSTANCES is not defined. Please define it in `main.h` to use less than the maximum number of SPI instances available on your MCU"
#define WS2812SPI_MAX_INSTANCES WS2812SPI_AVAILABLE_SPI_INSTANCES
#endif

#endif
