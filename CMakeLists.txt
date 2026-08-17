cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES C CXX)

add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

add_executable(lesson6_base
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
target_include_directories(lesson6_base PRIVATE src)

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

add_executable(hw6
    src/homework/homework_6.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw6 PRIVATE src)

add_executable(hw6_answer
    src/homework/homework_6_answer.c
    src/utils/log.c
    src/core/event.c
)
target_include_directories(hw6_answer PRIVATE src)
