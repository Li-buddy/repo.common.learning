# Lesson 2 — Compilation and linking

## Goal

Follow one C++ source file through preprocessing, compilation and assembly. Inspect the symbols in the resulting object files, then resolve the caller's reference by linking a static library.

## The four stages of a C++ build

Each `.cpp` file goes through preprocessing, compilation and assembly separately. The linker then combines their outputs with any required libraries. This exercise asks GCC to save the intermediate files so you can inspect them.

| Stage | Input → output in this exercise | What happens |
| --- | --- | --- |
| 1. Preprocessing | `add.cpp` and included headers → `add.ii` | Expands `#include` and macros and evaluates conditional directives such as `#ifdef`. The expanded source includes the declaration from `add.h`. |
| 2. Compilation | `add.ii` → `add.s` | Checks C++ syntax and types, instantiates the templates requested in `add.cpp`, and generates assembly. |
| 3. Assembly | `add.s` → `add.o` | Encodes the assembly as machine instructions in an object file with symbol and relocation information. |
| 4. Linking | `demo.o` and `libcommon_math.a` → `math_test` | Resolves the reference to `add<int>` in `demo.o` using the definition supplied by the library. |

```text
add.cpp  -> preprocess -> compile -> assemble -> add.o -> archive -> libcommon_math.a
demo.cpp -> preprocess -> compile -> assemble -> demo.o

demo.o + libcommon_math.a -> link -> math_test
```

**Archiving** is an additional step for a static library. It packages `add.o` into `libcommon_math.a` before the executable is linked. On Windows, the corresponding outputs are `.i`, `.asm`, `.obj`, `.lib` and `.exe`. MSVC's `/FA` emits the assembly listing as part of compilation.

## Working directory

Start in `examples/Lesson2_C++ compilation and linking/common.math/`. Run commands from the directory containing `CMakeLists.txt`. The exercises use the existing `public/add.h`, `private/src/add.cpp` and `private/test/demo.cpp`.

## Practice on Linux

This route uses GCC and GNU binutils.

### 1. Generate the intermediate files

```bash
mkdir -p build/lesson2-manual
g++ -std=c++17 -Ipublic -E private/src/add.cpp -o build/lesson2-manual/add.ii
g++ -std=c++17 -O0 -S build/lesson2-manual/add.ii -o build/lesson2-manual/add.s
g++ -c build/lesson2-manual/add.s -o build/lesson2-manual/add.o
g++ -std=c++17 -Ipublic -O0 -c private/test/demo.cpp -o build/lesson2-manual/demo.o
```

| File | What to look for |
| --- | --- |
| `add.ii` | The declaration from `add.h` appears before the template definition. |
| `add.s` | There are separate assembly functions for the two explicit instantiations. |
| `add.o` | The object file contains the compiled function definitions. |
| `demo.o` | The caller's object file has a reference to `add<int>`. |

### 2. Inspect and resolve the symbols

```bash
nm -C build/lesson2-manual/add.o | grep 'common::math::add'
nm -C build/lesson2-manual/demo.o | grep 'common::math::add'

ar rcs build/lesson2-manual/libcommon_math.a build/lesson2-manual/add.o
ar t build/lesson2-manual/libcommon_math.a

g++ build/lesson2-manual/demo.o build/lesson2-manual/libcommon_math.a -o build/lesson2-manual/math_test
./build/lesson2-manual/math_test
```

In a typical GCC build, `nm` shows `W` for the weak definitions of `add<int>` and `add<double>` in `add.o`. It shows `U` for the undefined reference to `add<int>` in `demo.o`. The archive contains `add.o`. The linked executable prints `15`.

### 3. Reproduce a linker error

Run this as a separate command after the successful build.

```bash
g++ build/lesson2-manual/demo.o -o build/lesson2-manual/missing-library
```

Expect an `undefined reference` to `common::math::add<int>`. The object file compiled successfully, but the linker received no definition of the symbol.

## Practice on Windows

Run from the **x64 Native Tools Command Prompt for VS 2022**.

```bat
mkdir build\lesson2-manual
cl /nologo /std:c++17 /Ipublic /P /Fibuild\lesson2-manual\add.i private\src\add.cpp
cl /nologo /std:c++17 /Ipublic /c /FA /Fabuild\lesson2-manual\add.asm /Fobuild\lesson2-manual\add.obj private\src\add.cpp
cl /nologo /std:c++17 /Ipublic /c /Fobuild\lesson2-manual\demo.obj private\test\demo.cpp

dumpbin /symbols build\lesson2-manual\add.obj | findstr /L /C:"add@"
dumpbin /symbols build\lesson2-manual\demo.obj | findstr /L /C:"add@"

lib /nologo /OUT:build\lesson2-manual\common_math.lib build\lesson2-manual\add.obj
cl /nologo build\lesson2-manual\demo.obj build\lesson2-manual\common_math.lib /Febuild\lesson2-manual\math_test.exe
build\lesson2-manual\math_test.exe
```

In `dumpbin`, find the mangled `add<int>` symbol. The reference in `demo.obj` has an `UNDEF` entry. To reproduce the missing-library case, repeat the link command without `common_math.lib` and give the output a separate name. Expect `LNK2019`.

## Completion check

- [ ] I can explain what each build stage reads and produces.
- [ ] I generated the preprocessed source, assembly listing and object files.
- [ ] I identified the object that defines `add<int>` and the object that references it.
- [ ] I linked and ran the program.
- [ ] I reproduced the missing-library error and can explain why it occurs during linking.
