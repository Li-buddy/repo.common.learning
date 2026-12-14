cmake_minimum_required(VERSION 3.16)

project(common_math LANGUAGES CXX VERSION 1.0)

add_library(common_math STATIC private/src/add.cpp)

target_compile_features(common_math PUBLIC cxx_std_17)

# Specify the header search directory
target_include_directories(common_math PUBLIC public/include)

include(CTest)

if(BUILD_TESTING)
	add_executable(math_test private/test/add_test.cpp )
	# Link the common_math library to the math_test executable
	target_link_libraries(math_test PRIVATE common_math)
	add_test(NAME common_math.add COMMAND common_math_tests)
endif()
