cmake_minimum_required(VERSION 3.16)
project(cpp_test VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(cpp_test main.cpp)

install(TARGETS cpp_test RUNTIME DESTINATION bin)
