cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES CXX)

add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp_advanced
    src/main.cpp
    src/core/module_registry.cpp
    src/core/command.cpp
    src/app/heartbeat_module.cpp
    src/app/hello_module.cpp
    src/app/chassis_module.cpp
    src/app/gimbal_module.cpp
    src/app/gimbal_states.cpp
    src/app/shooter_module.cpp
    src/app/shooter_states.cpp
    src/app/led_indicator_module.cpp
    src/hw/chassis_hw.cpp
    src/hw/gimbal_hw.cpp
    src/utils/log.cpp
    src/config/robot_config.cpp
)
target_include_directories(cpp_advanced PRIVATE src)
