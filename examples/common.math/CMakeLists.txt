cmake_minimum_required(VERSION 3.16)

project(math_test VERSION 1.0)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


add_executable(${PROJECT_NAME} private/src/add.cpp private/test/demo.cpp )


# Specify the header search directory
target_include_directories(${PROJECT_NAME} PRIVATE public)