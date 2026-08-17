cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES C CXX)

add_executable(lesson2_base
    src/main.c
    src/core/module_registry.c
    src/app/heartbeat_module.c
    src/app/hello_module.c
    src/utils/log.c
    src/config/config.c
)
target_include_directories(lesson2_base PRIVATE src)

add_executable(hw1 src/homework/homework_1.c src/utils/log.c)
target_include_directories(hw1 PRIVATE src)

add_executable(hw1_answer src/homework/homework_1_answer.c src/utils/log.c)
target_include_directories(hw1_answer PRIVATE src)
