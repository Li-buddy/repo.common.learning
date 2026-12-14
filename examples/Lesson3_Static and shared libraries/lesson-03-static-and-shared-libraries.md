# Lesson 3 — Static and shared libraries

## Goal

Build the same `common_math` target as a static library and a shared library. Inspect both executables to see when each one needs the library file.

## Working directory

Start in `examples/Lesson3_Static and shared libraries/common.math/`. Run commands from the directory containing `CMakeLists.txt`.

The current CMake configuration leaves the type out of `add_library(common_math private/src/add.cpp)`, so `BUILD_SHARED_LIBS` selects the library type. The project defaults to `ON`. The two commands below pass the option explicitly and use different build directories. On Windows, the project enables `WINDOWS_EXPORT_ALL_SYMBOLS` for the shared target so CMake can generate the DLL exports from the object files. [CMake library type option](https://cmake.org/cmake/help/latest/variable/BUILD_SHARED_LIBS.html) · [CMake Windows export property](https://cmake.org/cmake/help/latest/prop_tgt/WINDOWS_EXPORT_ALL_SYMBOLS.html)

## Practice on Windows

Run from the **x64 Native Tools Command Prompt for VS 2022** with CMake and Ninja on the path.

```bat
cmake -S . -B build\lesson3-static -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_SHARED_LIBS=OFF
cmake --build build\lesson3-static

cmake -S . -B build\lesson3-shared -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_SHARED_LIBS=ON
cmake --build build\lesson3-shared

build\lesson3-static\math_test.exe
build\lesson3-shared\math_test.exe

dumpbin /dependents build\lesson3-static\math_test.exe
dumpbin /dependents build\lesson3-shared\math_test.exe
dumpbin /exports build\lesson3-shared\common_math.dll
```

Both executables should print `15`. In the shared build, find `common_math.dll` in the executable's dependencies and look for the exported `add` functions in the DLL. The static build's dependencies can still include Windows and C++ runtime DLLs. [Microsoft DUMPBIN /DEPENDENTS](https://learn.microsoft.com/en-us/cpp/build/reference/dependents?view=msvc-170)

You should see a `common_math.lib` in both directories. In the static build it is an object archive. In the shared build it is the import library used at link time, and `common_math.dll` provides the implementation at runtime.

## Practice on Linux

Run with CMake, GCC, Make and GNU binutils installed.

```bash
cmake -S . -B build/lesson3-static -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DBUILD_SHARED_LIBS=OFF
cmake --build build/lesson3-static

cmake -S . -B build/lesson3-shared -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DBUILD_SHARED_LIBS=ON
cmake --build build/lesson3-shared

./build/lesson3-static/math_test
./build/lesson3-shared/math_test

ar t build/lesson3-static/libcommon_math.a
readelf -d build/lesson3-static/math_test | grep NEEDED
readelf -d build/lesson3-shared/math_test | grep NEEDED
nm -D -C build/lesson3-shared/libcommon_math.so | grep 'common::math::add'
```

Both executables should print `15`. Compare the `NEEDED` entries. The shared build should list `libcommon_math.so`. The static build may list system libraries and should have no `libcommon_math.so` entry.

## Check what happens at runtime

Use only the library in your **local exercise build directory**. Temporarily rename `common_math.dll` or `libcommon_math.so` in the shared build, then run each executable again. The static executable should still print `15`. The shared executable should fail to start if the loader cannot find another copy of the library. Restore the original filename and verify the shared executable works again.

## Completion check

- [ ] Both versions build and print `15`.
- [ ] I can identify the static archive, shared library and Windows import library.
- [ ] I can show which executable records a dependency on the shared library.
- [ ] I tested the missing-library case and restored the library.
- [ ] I can explain why a static library change requires relinking the executable and why sharing a DLL or `.so` requires binary compatibility.
