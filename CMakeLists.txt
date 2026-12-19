cmake_minimum_required(VERSION 3.13)

set(PICO_SDK_PATH ${CMAKE_CURRENT_LIST_DIR}/pico-sdk)

# Target board.
if(NOT PICO_BOARD)
    set(PICO_BOARD pimoroni_tiny2040)
endif()

include(pico_sdk_import.cmake)

project(picotp C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(picotp
    main.c
    secret.c
    platform_pico.c
)

# stdio over USB CDC only, no UART
pico_enable_stdio_usb(picotp 1)
pico_enable_stdio_uart(picotp 0)

target_link_libraries(picotp pico_stdlib hardware_watchdog)

pico_add_extra_outputs(picotp)
