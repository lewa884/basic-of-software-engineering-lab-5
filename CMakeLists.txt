cmake_minimum_required(VERSION 3.10)
project(lab5 CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab5 main.cpp task.cpp)
add_executable(task_test task_test.cpp task.cpp)

enable_testing()
add_test(NAME unit_tests COMMAND task_test)
