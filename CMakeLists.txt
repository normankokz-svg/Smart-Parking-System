cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w CACHE STRING "Board type")
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(pico_sdk_import.cmake)

project(SmartParkingSystem C CXX ASM)

pico_sdk_init()

add_executable(SmartParkingSystem
    main.cpp
    Button.cpp
    LED.cpp
    ParkingController.cpp
)

target_link_libraries(SmartParkingSystem
    pico_stdlib
    hardware_adc
)

pico_enable_stdio_usb(SmartParkingSystem 1)
pico_enable_stdio_uart(SmartParkingSystem 0)

pico_add_extra_outputs(SmartParkingSystem)