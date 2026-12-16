cmake_minimum_required(VERSION 3.16)

project(common_math LANGUAGES CXX VERSION 1.0)

add_library(common_math STATIC private/src/add.cpp)

target_compile_features(common_math PUBLIC cxx_std_17)

# Specify the header search directory
# easier to use target_include_directories() instead of include_directories() 
# because it allows you to specify the scope of the include directories (PUBLIC, PRIVATE, INTERFACE).
target_include_directories(common_math PUBLIC public/include)

# interface
# A header-only library is a common use for INTERFACE because consumers compile its headers.
# target_include_directories(common_math INTERFACE public/include)

# Enable testing
# It creates a BUILD_TESTING option, which defaults to ON. 
# When that option is on, the module calls enable_testing() so CMake can generate the test information that ctest reads from your build directory.
include(CTest)

# the bool option BUILD_TESTING is set to ON by default, so the test will be built and run.
if(BUILD_TESTING)
	add_executable(math_test private/test/add_test.cpp )
	# Link the common_math library to the math_test executable
	target_link_libraries(math_test PRIVATE common_math)
	# Add the test to CTest
	# tells CTest "Register a test called common_math.add and run math_test when that test is selected."
	add_test(NAME common_math.add COMMAND math_test)
endif()

