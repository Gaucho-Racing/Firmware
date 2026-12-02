# TODO

# See ../Testbench/testbench.cmake for an example of what to put here
# example here: https://github.com/Gaucho-Racing/Firmware/blob/main/CONTRIBUTING.md
add_project(
    NAME "SuspensionSensors"
    PATH "SuspensionSensors"
    SERIES "h5"
    SPECIFIER "h503rbt6" # https://github.com/STMicroelectronics/stm32h5xx-hal-driver/tree/v1.7.0
    HAL_GIT_TAG "v1.7.0" # https://github.com/STMicroelectronics/cmsis-device-h5/tree/v1.7.0
    CMSIS_GIT_TAG "v1.7.0" # https://htmlpreview.github.io/?https://github.com/STMicroelectronics/STM32CubeH5/blob/main/Release_Notes.html
    CMSIS_MAJOR "5"
)
