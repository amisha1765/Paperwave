cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2 CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(PaperWave_SD_Test C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(PaperWave_SD_Test
    src/main.c
    src/sd_card.c
    src/neopixel.c
)

# Compile the WS2812 PIO program and generate ws2812.pio.h
pico_generate_pio_header(PaperWave_SD_Test ${CMAKE_CURRENT_LIST_DIR}/src/ws2812.pio)

target_include_directories(PaperWave_SD_Test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(PaperWave_SD_Test
    pico_stdlib
    hardware_spi
    hardware_gpio
    hardware_pio
)

pico_enable_stdio_usb(PaperWave_SD_Test 1)
pico_enable_stdio_uart(PaperWave_SD_Test 0)
pico_add_extra_outputs(PaperWave_SD_Test)
