cmake_minimum_required(VERSION 3.15)
project(RobotFramework LANGUAGES C CXX)

add_executable(lesson2_base src/main.c src/log.c src/config.c src/heartbeat_module.c src/hello_module.c)

add_executable(hw1 src/homework/homework_1.c src/log.c)
target_include_directories(hw1 PRIVATE src)

add_executable(hw1_answer src/homework/homework_1_answer.c src/log.c)
target_include_directories(hw1_answer PRIVATE src)
