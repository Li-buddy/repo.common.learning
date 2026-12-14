cmake_minimum_required(VERSION 3.16)

project(common_math VERSION 1.0)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

option(BUILD_SHARED_LIBS "Build common_math as a shared libraries" ON)

add_library(common_math private/src/add.cpp)

if(WIN32 AND BUILD_SHARED_LIBS)
    set_target_properties(common_math PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# Specify the header search directory
target_include_directories(common_math PUBLIC public)

add_executable(math_test private/test/demo.cpp )

# Link the common_math library to the math_test executable
target_link_libraries(math_test PRIVATE common_math)
