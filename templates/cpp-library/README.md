 ctest --output-on-failure 
 should run under the build generated detail platform folder

Here are the CMake commands we¡¯ve used so far in your **Lesson 5 `common_math` project**, in the order they appear in `CMakeLists.txt`.

| Command in your project | What it does |
|---|---|
| `cmake_minimum_required(VERSION 3.16)` | Requires CMake 3.16 or newer. |
| `project(common_math LANGUAGES CXX VERSION 1.0)` | Names the project `common_math`, sets its version to `1.0`, and enables C++. |
| `add_library(common_math STATIC private/src/add.cpp)` | Creates the `common_math` static library target from `add.cpp`. |
| `target_compile_features(common_math PUBLIC cxx_std_17)` | Requires C++17 or newer for the library and targets that link to it. |
| `target_include_directories(common_math PUBLIC public/include)` | Adds `public/include` to the header search path for the library and its consumers. |
| `include(CTest)` | Loads CMake¡¯s testing module and provides the `BUILD_TESTING` option, which defaults to `ON`. |
| `if(BUILD_TESTING)` ¡­ `endif()` | Controls whether CMake creates the test executable and registers the test. |
| `add_executable(math_test private/test/add_test.cpp)` | Creates the `math_test` executable target. |
| `target_link_libraries(math_test PRIVATE common_math)` | Links the test to `common_math` and gives it access to the library¡¯s public include path and C++17 requirement. |
| `add_test(NAME common_math.add COMMAND math_test)` | Registers `common_math.add` in CTest and tells it to run `math_test`. |

**Commands we¡¯ve run in the terminal**

| Command | What it does |
|---|---|
| `cmake -S . -B build -DBUILD_TESTING=ON` | Configures the project and generates build files in `build` with tests enabled. |
| `cmake --build build` | Builds the library and test executable. |
| `cmake -E chdir build ctest --output-on-failure` | Runs the registered tests from `build` and shows test output if one fails. |

Use your actual build directory in place of `build`. The name **`math_test`** is what you build, and **`common_math.add`** is what you see in the CTest report. 