#[[
Required components (orderless)
- Link options for the GCC linker script
- Compile definitions for the chip subfamily
- Includes for the project
- Sources for the project
- Additional link libraries for the project
]]

target_link_options(
	${TARGET_NAME}
	PRIVATE
		-T
		"${CMAKE_CURRENT_SOURCE_DIR}/STM32H503xx_FLASH.ld"
)

target_compile_definitions(${TARGET_NAME} PRIVATE STM32H503xx)

target_include_directories(
	${TARGET_NAME}
	PRIVATE
		Core/Inc
		Application/Inc
		# TODO: Move to repo library import location
		VL53L4ED_ULD_V1.1.3/Platform
		VL53L4ED_ULD_V1.1.3/VL53L4ED_ULD_Driver
)

target_sources(
	${TARGET_NAME}
	PRIVATE
		Core/Src/fdcan.c
		Core/Src/gpio.c
		Core/Src/i2c.c
		Core/Src/icache.c
		Core/Src/main.c
		Core/Src/stm32h5xx_hal_msp.c
		Core/Src/stm32h5xx_it.c
		Core/Src/syscalls.c
		Core/Src/sysmem.c
		Core/Src/system_stm32h5xx.c
		startup_stm32h503xx.s
		# TODO: Move to repo library import location
		Application/Src/platform.c
		VL53L4ED_ULD_V1.1.3/VL53L4ED_ULD_Driver/VL53L4ED_api.c
		VL53L4ED_ULD_V1.1.3/VL53L4ED_ULD_Driver/VL53L4ED_calibration.c
)

target_link_libraries(
	${TARGET_NAME}
	PRIVATE
		LOGOMATIC_LIB
		CUBE_CAN_LIB
)
