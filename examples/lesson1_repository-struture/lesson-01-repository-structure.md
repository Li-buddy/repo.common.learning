# Lesson 1 — Repository structure and design

## Goal

Build a small static library with a public header and a separate consumer. Use the same boundaries when reviewing a larger C++ repository.

## Working directory

Start in `examples/common.math/` in `repo.common.learning`.

```text
common.math/
├── CMakeLists.txt
├── public/
│   └── add.h
└── private/
    ├── src/
    │   └── add.cpp
    └── test/
        └── demo.cpp
```

| File | Responsibility |
| --- | --- |
| `public/add.h` | Declares the `common::math::add` template for callers. |
| `private/src/add.cpp` | Defines the template and explicitly instantiates `int` and `double`. |
| `private/test/demo.cpp` | Uses the public header and prints the result. It serves as a smoke test. |
| `CMakeLists.txt` | Defines the library, executable and dependency between them. |

## Practice

### 1. Trace the dependency

Open `demo.cpp` and follow `#include "add.h"` to the declaration. Then find the implementation and the explicit instantiations in `add.cpp`. The library currently supplies `add<int>` and `add<double>`.

### 2. Check the target configuration

Find these four lines in `CMakeLists.txt`.

```cmake
add_library(common_math STATIC private/src/add.cpp)
target_include_directories(common_math PUBLIC public)

add_executable(math_test private/test/demo.cpp)
target_link_libraries(math_test PRIVATE common_math)
```

The `PUBLIC` include directory applies to `common_math` and propagates to its consumers. The dependency on `common_math` gives `math_test` both the include path and the library it needs at link time.

### 3. Build and run

On Linux with CMake, GCC and Make installed, run:

```bash
cmake -S . -B build/lesson1 -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/lesson1 --verbose
./build/lesson1/math_test
```

On Windows with CMake and Ninja available, run from the **x64 Native Tools Command Prompt for VS 2022**:

```bat
cmake -S . -B build\lesson1 -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build\lesson1 --verbose
build\lesson1\math_test.exe
```

Expected output:

```text
Result of adding 5 and 10 is: 15
```

Find the static library in the build directory. It is typically `libcommon_math.a` on Linux or `common_math.lib` on Windows.

## Completion check

- [ ] I can locate the declaration, implementation and caller.
- [ ] I can explain how `math_test` gets the header search path.
- [ ] I can find the library and executable in the build output.
- [ ] The executable prints `15`.

**Pattern to reuse:** expose the headers that callers need and put implementation sources on the library target. Keep the executable dependent on the library target so a second consumer can reuse the same build configuration.
