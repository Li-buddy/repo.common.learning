# Lesson 6 — Configure, generate, and build with CMake

**Phase 2 · Modern CMake · 30–40 minutes**

## Goal

Build the same `common_math` sources twice while changing only `BUILD_TESTING`. Trace that option from the CMake cache to the generated Ninja rules and the test you can run.

Work from `templates/cpp-library/` in `repo.common.learning`, where `CMakeLists.txt` defines `common_math`, `math_test`, and the CTest entry `common_math.add`. Use CMake 3.16 or newer, Ninja, and a C++17 compiler. On Windows, open the **x64 Native Tools Command Prompt for VS 2022**. On Linux, use a terminal with GCC or Clang on your `PATH`. The commands below work in both shells.

Use fresh `build/lesson06/tests-on` and `build/lesson06/tests-off` directories for the first run. If you have already used those names, pick two new names throughout the exercise.

## Step 1 — Configure and generate twice

```sh
cmake -S . -B build/lesson06/tests-on -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake -S . -B build/lesson06/tests-off -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=OFF
```

- `-S .` tells CMake where to read the project. Each `-B` creates a separate build directory.
- `-G Ninja` selects the program that will execute the generated rules. `CMAKE_BUILD_TYPE=Debug` selects the configuration for this single-configuration generator.
- During **configure**, CMake evaluates `CMakeLists.txt`, checks the compiler, and decides whether to define `math_test`. During **generate**, it writes a `build.ninja` for each directory.

**Checkpoint:** Both directories now contain `CMakeCache.txt` and `build.ninja`. In these fresh directories the project library and test executable will appear after the build step. CMake can compile small compiler checks during configuration.

## Step 2 — Inspect the caches

```sh
cmake -N -L build/lesson06/tests-on
cmake -N -L build/lesson06/tests-off
```

`-N` loads the existing cache in view mode. `-L` lists ordinary cached settings. Look for `BUILD_TESTING:BOOL=ON` in the first directory and `BUILD_TESTING:BOOL=OFF` in the second. Both show `CMAKE_BUILD_TYPE:STRING=Debug`.

Open each `CMakeCache.txt` and search for `CMAKE_GENERATOR` and `CMAKE_CXX_COMPILER` to see which generator and compiler that directory recorded.

**Checkpoint:** Before building, predict which directory has a rule for `math_test`. The `if(BUILD_TESTING)` block in the template determines the answer.

## Step 3 — Build and verify

```sh
cmake --build build/lesson06/tests-on --verbose
cmake --build build/lesson06/tests-off
cmake -E chdir build/lesson06/tests-on ctest --output-on-failure
cmake -E chdir build/lesson06/tests-off ctest -N
```

- **Tests on.** Ninja builds the library and `math_test`. In the verbose output, find the command compiling `add.cpp`, then the command linking `math_test`. CTest should show one test named `common_math.add`.
- **Tests off.** Ninja builds the library. CTest should list `Total Tests: 0`. The static library is typically `common_math.lib` with MSVC or `libcommon_math.a` with GCC or Clang on Linux.

Check your prediction by asking Ninja for the test target in the tests-off directory. The expected result is `unknown target 'math_test'`.

```sh
cmake --build build/lesson06/tests-off --target math_test
```

The executable target is `math_test`. Its label in the CTest report is `common_math.add`. At the verified template revision, the executable prints the result and returns `0`. This lesson uses it to observe build and test registration. Checking the arithmetic result is the separate Lesson 5 exercise.

## Step 4 — Reconfigure an existing build directory

First, configure the same directory again with the option omitted.

```sh
cmake -S . -B build/lesson06/tests-off
cmake -N -L build/lesson06/tests-off
```

**Checkpoint:** The cache still shows `BUILD_TESTING:BOOL=OFF`. CMake reuses that directory’s saved setting.

Now explicitly switch it on.

```sh
cmake -S . -B build/lesson06/tests-off -DBUILD_TESTING=ON
cmake -N -L build/lesson06/tests-off
cmake --build build/lesson06/tests-off
cmake -E chdir build/lesson06/tests-off ctest --output-on-failure
```

**Checkpoint:** The directory name stays `tests-off`, but its cache now says `ON`, its regenerated build rules include `math_test`, and CTest runs one test. On the verified Linux run, Ninja reused the existing library and compiled and linked only the newly enabled test target.

## Optional practice — How Ninja and Make run a build

**Allow 5–10 minutes on Linux with `g++`, Ninja, and Make installed.**

CMake reads `CMakeLists.txt` and generates instructions for the build tool. With `-G Ninja`, it writes `build.ninja` for Ninja. With `-G "Unix Makefiles"`, it writes Makefiles for Make. Both tools read dependencies, decide which outputs are out of date, and launch the commands that produce those outputs. The compiler and linker produce the object files and executables. [Ninja manual](https://ninja-build.org/manual.html) · [CMake Ninja generator](https://cmake.org/cmake/help/v3.16/generator/Ninja.html) · [CMake Unix Makefiles generator](https://cmake.org/cmake/help/v3.16/generator/Unix%20Makefiles.html)

### 1. Build directly with Ninja

In a new empty directory, save `hello.cpp`.

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello from Ninja!\n";
}
```

In the same directory, save `build.ninja`.

```ninja
rule compile
  command = g++ -c $in -o $out

rule link
  command = g++ $in -o $out

build hello.o: compile hello.cpp
build hello: link hello.o
default hello
```

`build hello.o: compile hello.cpp` says that `hello.o` is the output, `compile` is the rule, and `hello.cpp` is the input. Ninja substitutes `$in` and `$out` in the rule. When it sees `default hello`, it follows the dependencies back to `hello.cpp`, compiles the object file, and then links the executable.

```sh
ninja -v
./hello
ninja -v
touch hello.cpp
ninja -v
```

**Checkpoint:** On the first run, expect `g++ -c hello.cpp -o hello.o`, then `g++ hello.o -o hello`. The program prints `Hello from Ninja!`. The second Ninja run should report `ninja: no work to do.` Updating the source timestamp with `touch` makes both build commands run again.

### 2. Compare the same rules in Make

Copy `hello.cpp` into a second empty directory and create this `Makefile` beside it. Use a tab at the start of each recipe line.

```makefile
hello: hello.o
	g++ $< -o $@

hello.o: hello.cpp
	g++ -c $< -o $@
```

Run `make` and `./hello` from that directory. Here, `$<` is the first prerequisite and `$@` is the target. Both versions run the same compile and link commands. The Ninja example factors the commands into named rules. The Make example puts each command directly in the target’s recipe.

Ninja is useful on projects where checking a large dependency graph and scheduling incremental work takes noticeable time. It runs independent jobs in parallel by default. Make also supports parallel jobs, for example `make -j4`. A CMake build directory uses the tool selected by its generator.

### 3. Find the same commands in `common_math`

Back in `templates/cpp-library/`, use Ninja’s command inspection tool on the generated build from Step 1.

```sh
ninja -C build/lesson06/tests-on -t commands math_test
```

This lists the commands for `math_test` and its dependencies, including the compile, archive, and link steps. It works even when the files are already up to date. Change build options in CMake and let it update the generated Ninja rules.

**Verification:** The handwritten Makefile was run through a clean build, a repeat build, and a rebuild after `touch`. The corresponding Ninja trace shows the expected output for the handwritten rules. The main Lesson 6 CMake and Ninja workflow was verified with `common_math` on Linux.

## Optional Linux comparison — Generate Makefiles

Use a new build directory to try a different generator with the same project and options.

```sh
cmake -S . -B build/lesson06/make -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build/lesson06/make
cmake -E chdir build/lesson06/make ctest --output-on-failure
```

Find `Makefile` in that directory. The same `cmake --build` command now delegates to Make. The library, test target, and CTest name remain the same.

## What to reuse from AxisProfile

AxisProfile’s Visual Studio settings use Ninja for the Windows x64 profile and Unix Makefiles for the Linux x64 profile. The output paths include the target and configuration. This lets two builds of the same sources keep separate caches and outputs. The practice uses `tests-on` and `tests-off` to apply the same directory separation to one setting. [Windows configuration](https://github.com/Li-buddy/commaxisprofile/blob/71f966dd5d4c21a360ef905d873f0f86db3548b8/CMakeSettings.json#L16) · [Linux configuration](https://github.com/Li-buddy/commaxisprofile/blob/71f966dd5d4c21a360ef905d873f0f86db3548b8/CMakeSettings.json#L50)

## Finish check

- Explain what `CMakeCache.txt`, `build.ninja`, and `math_test` each represent.
- Show `BUILD_TESTING=ON` and `OFF` in separate caches before changing the second directory.
- Predict what happens when you omit the option on reconfigure and what changes when you explicitly switch it on.
- Explain why Make and Ninja run the same commands for `hello`, and what makes those commands run again after an incremental change.

Verified with the template at commit `79ebef2` on Linux using GCC 14.2, CMake 3.16.8, Ninja, and GNU Make. The Windows commands use the same CMake and CTest entry points and are included for your MSVC setup. [Template revision](https://github.com/Li-buddy/repo.common.learning/tree/79ebef25a991da690532e48e60552d9977d230a7/templates/cpp-library) · [CMake command-line reference](https://cmake.org/cmake/help/v3.16/manual/cmake.1.html) · [CTest module](https://cmake.org/cmake/help/v3.16/module/CTest.html)
