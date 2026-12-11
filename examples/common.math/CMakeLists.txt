cmake_minimum_required(VERSION 3.16)

project(common_math VERSION 1.0)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)



add_library(common_math STATIC private/src/add.cpp)

# Specify the header search directory
target_include_directories(common_math PUBLIC public)

add_executable(math_test private/test/demo.cpp )

# Link the common_math library to the math_test executable
target_link_libraries(math_test PRIVATE common_math)
