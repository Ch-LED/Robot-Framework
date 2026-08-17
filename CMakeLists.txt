cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES C CXX)

add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

add_executable(lesson5_base
    src/main.c
    src/core/module_registry.c
    src/core/command.c
    src/core/event.c
    src/app/heartbeat_module.c
    src/app/hello_module.c
    src/app/chassis_app.c
    src/app/gimbal_app.c
    src/app/shooter_app.c
    src/app/led_indicator_module.c
    src/hw/chassis_hw.c
    src/hw/gimbal_hw.c
    src/utils/log.c
    src/config/config.c
)
target_include_directories(lesson5_base PRIVATE src)

add_executable(hw3
    src/homework/homework_3.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw3 PRIVATE src)

add_executable(hw3_answer
    src/homework/homework_3_answer.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw3_answer PRIVATE src)

add_executable(hw5
    src/homework/homework_5.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw5 PRIVATE src)

add_executable(hw5_answer
    src/homework/homework_5_answer.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw5_answer PRIVATE src)
