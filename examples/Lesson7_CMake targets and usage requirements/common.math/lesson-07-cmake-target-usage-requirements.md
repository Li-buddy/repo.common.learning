# Lesson 7 — CMake targets and usage requirements

**Phase 2 · Modern CMake · 30–40 minutes**

## Goal

Predict which target receives an include path or a language requirement, then check the compiler commands. Use the `common_math` static library and its consumer, `math_test`. Both `private/src/add.cpp` and `private/test/add_test.cpp` include `common/math/add.h`.

A **usage requirement** is a setting a target supplies to its consumers. For `target_include_directories` and `target_compile_features`, choose a scope by asking who needs the setting.

- `PRIVATE` applies it to the target’s own compilation.
- `INTERFACE` supplies it to consumers only.
- `PUBLIC` does both.

The command `target_link_libraries(math_test PRIVATE common_math)` makes `math_test` a consumer. It receives the include paths and compile features that `common_math` publishes. Here `PRIVATE` describes the dependency from the perspective of `math_test`. [CMake target include directories](https://cmake.org/cmake/help/v3.16/command/target_include_directories.html) · [CMake target link libraries](https://cmake.org/cmake/help/v3.16/command/target_link_libraries.html)

## 1. Make a practice copy

Start at the root of `repo.common.learning`. Use Linux with GCC and Ninja, or the x64 Native Tools Command Prompt for VS 2022 with Ninja. These CMake commands copy the source and build definition into a new lesson directory. Use a fresh directory name if you already have work at this path.

```sh
cmake -E make_directory examples/lesson07-usage-requirements
cmake -E copy templates/cpp-library/CMakeLists.txt examples/lesson07-usage-requirements/CMakeLists.txt
cmake -E copy_directory templates/cpp-library/private examples/lesson07-usage-requirements/private
cmake -E copy_directory templates/cpp-library/public examples/lesson07-usage-requirements/public
cd examples/lesson07-usage-requirements
```

## 2. Establish the working baseline

Find these three lines in the copied `CMakeLists.txt`. The first two publish requirements. The third connects the test to the library.

```cmake
target_compile_features(common_math PUBLIC cxx_std_17)
target_include_directories(common_math PUBLIC public/include)
# Inside if(BUILD_TESTING)
target_link_libraries(math_test PRIVATE common_math)
```

Configure, build, and run CTest.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DCMAKE_CXX_STANDARD=14 -DCMAKE_CXX_EXTENSIONS=OFF -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build --target math_test --verbose
cmake -E chdir build ctest --output-on-failure
```

The C++14 setting gives the experiment a visible starting point. The target-level C++17 requirement raises the language mode for both the library and its consumer. Disabling compiler extensions makes the GCC flags easier to read.

**Checkpoint.** Open `build/compile_commands.json` and find the entries for `add.cpp` and `add_test.cpp`. Both should have `public/include` on their include path. In the verified GCC run, both had `-std=c++17`. With MSVC, look for the include path and `/std:c++17`. CTest should run `common_math.add`. [Compile command export](https://cmake.org/cmake/help/v3.16/variable/CMAKE_EXPORT_COMPILE_COMMANDS.html)

## 3. Give the include path to the library only

Replace the existing include-directory line with this line. Keep `target_compile_features` and `target_link_libraries` as they were.

```cmake
target_include_directories(common_math PRIVATE public/include)
```

Predict which target will fail. Then build each target explicitly.

```sh
cmake -S . -B build
cmake --build build --target common_math
cmake --build build --target math_test --verbose
```

**Expected result.** The library target succeeds, possibly with `no work to do`. The test compilation fails at `#include "common/math/add.h"` in `add_test.cpp`. Compare the two entries in `compile_commands.json`. Only the library’s compile command now contains `public/include`. The failure happens before the final link step.

## 4. Give the include path to consumers only

Replace the same line again.

```cmake
target_include_directories(common_math INTERFACE public/include)
```

```sh
cmake -S . -B build
cmake --build build --target common_math --verbose
```

**Expected result.** This time `add.cpp` fails to find the header. The compile database still shows the include path for `add_test.cpp`. An `INTERFACE` requirement can be inspected on the consumer’s generated command even when the library build fails. A header-only library is a common use for `INTERFACE` because consumers compile its headers.

## 5. Trace the C++17 requirement

Restore the include path to `PUBLIC`. Change just the compile feature to `PRIVATE`.

```cmake
target_include_directories(common_math PUBLIC public/include)
target_compile_features(common_math PRIVATE cxx_std_17)
```

```sh
cmake -S . -B build
```

Open `build/compile_commands.json` again. The verified GCC command for `add.cpp` used `-std=c++17`, while the one for `add_test.cpp` used `-std=c++14`. On MSVC the default C++14 mode can appear as an omitted standard flag. Use the generated commands as evidence because some compilers accept nested namespaces in an older mode as an extension. [CMake compile features](https://cmake.org/cmake/help/v3.16/command/target_compile_features.html)

Restore `target_compile_features(common_math PUBLIC cxx_std_17)`. Both translation units need to parse the public header’s `namespace common::math` syntax.

```sh
cmake -S . -B build
cmake --build build --target math_test --verbose
cmake -E chdir build ctest --output-on-failure
```

**Finish check.** Explain why the include path and C++17 requirement belong on `common_math` as `PUBLIC`, while `math_test` can link `common_math` as `PRIVATE`. Point to the command that lost the include path in each of the two failed builds.

## Design review — AxisProfile

Open the library’s `CMakeLists.txt` and look at the command name immediately above the list of include paths. The file uses directory-level `include_directories(...)` and places `PRIVATE` before several paths. That command accepts directory arguments and treats `PRIVATE` as a directory name. Target-level scope keywords belong to `target_include_directories(...)`. For the reusable template, attach a real internal include directory with `PRIVATE`, and publish the include root that consumers need with `PUBLIC`. [AxisProfile library CMake file](https://github.com/Li-buddy/commaxisprofile/blob/71f966dd5d4c21a360ef905d873f0f86db3548b8/private/src/lib/CMakeLists.txt#L26) · [CMake directory-level include command](https://cmake.org/cmake/help/v3.16/command/include_directories.html)

Verified with GCC 14.2, CMake 3.16.8, and Ninja on Linux. The checks covered the two expected compilation failures, the effective C++ standard for each target, and CTest after restoring `PUBLIC`. The Windows commands are provided for the MSVC setup. [Practice template](https://github.com/Li-buddy/repo.common.learning/tree/19cf61d672eaa72bb5d0775803fb62bd65fa2fef/templates/cpp-library)
