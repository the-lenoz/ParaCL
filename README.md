# Blazingly fast ParaCL implementation

## Key features:
  🚀 Blazingly fast

  🦀 Written in C++
  
  🩼 ParaCL language support
  
  ✊ Written _MANUALLY_

*(Only integer sum parser now supported)*



## Building and testing

The project requires CMake 3.28 or newer, Ninja, a C++23 compiler with C++
modules support, Flex, Bison, Boost Graph, Python, pytest, and pexpect. The CI
uses Clang 18, `clang-scan-deps-18`, and the GCC 14 standard library. CMake downloads CLI11 and fmt during
configuration, so network access is required on the first build.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++-18 -DCMAKE_CXX_FLAGS=--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/14 -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure --no-tests=error
```

Check the formatting of tracked C++ files using clang-format 18:

```sh
git ls-files -z -- '*.cpp' '*.cppm' '*.cc' '*.h' '*.hpp' | xargs -0 -r clang-format-18 --dry-run --Werror
```
