cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES C CXX)

add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

add_executable(lesson3_base
    src/main.c
    src/core/module_registry.c
    src/core/command.c
    src/core/event.c
    src/app/heartbeat_module.c
    src/app/hello_module.c
    src/utils/log.c
    src/config/config.c
)
target_include_directories(lesson3_base PRIVATE src)

add_executable(hw2
    src/homework/homework_2.c
    src/homework/homework_module.c
    src/app/heartbeat_module.c
    src/utils/log.c
    src/config/config.c
)
target_include_directories(hw2 PRIVATE src)

add_executable(hw2_answer
    src/homework/homework_2_answer.c
    src/homework/homework_module_answer.c
    src/app/heartbeat_module.c
    src/utils/log.c
    src/config/config.c
)
target_include_directories(hw2_answer PRIVATE src)
