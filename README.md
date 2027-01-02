# IT Academy C++ Exercises

[![Build and test](https://github.com/aliaksei-ivanou-by/it-academy-cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/aliaksei-ivanou-by/it-academy-cpp/actions/workflows/ci.yml)

Thirteen small C++17 programs from the 2018 IT Academy course. Each dated folder
keeps one session together. The examples progress from loops and sorting to
deep copies, templates and processing a file larger than memory.

## Build and test

Use CMake 3.24+, a C++17 compiler and Python 3.9+ for the tests.
On Windows use Visual Studio with Desktop development with C++ installed.
On Linux use GCC or Clang. Build from the repository root.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --parallel 2 --output-on-failure --no-tests=error
```

With a Visual Studio generator the executables are in `build/Release/`.
With a single-configuration generator they are in `build/`.
Add `-DBUILD_TESTING=OFF` at configure time for an application-only build without Python.

## Try it

Run `primes` on Linux with `echo 13 | ./build/primes` or in PowerShell with
`13 | .\build\Release\primes.exe`. The output is 2, 3, 5, 7, 11 and 13, one per line.

| Target | Input and behavior |
| --- | --- |
| `message_demo`, `fibonacci` | Print a fixed message or the first ten Fibonacci numbers. |
| `numbers` | Choose `all` (default), `even`, `odd` or `seven` as a command-line argument. Enter a non-negative upper bound on stdin. The range starts at zero and excludes the bound. |
| `primes` | Enter a non-negative upper bound. Includes the bound when prime. |
| `sort_inline`, `sort_split` | Enter a size from 0 to 10,000. Compare the generated values before and after bubble sort. Session 03 compiles the algorithm separately. |
| `array_copy`, `array_assign` | Observe independent arrays after copy construction and assignment. |
| `areas` | Double the area of a square and a rectangle through one virtual interface. |
| `stack_int`, `stack_template` | Compare the pop order of an original, an assigned stack and a copy. |
| `generate_file`, `sort_file` | Create and sort a file as described below. |

### File exercise

Use an empty working directory. Run `generate_file` and enter a count such as
`10`. It creates `array.txt` in the current directory and refuses to replace an
existing file. Then run `sort_file` in the same directory.

With a single-configuration Linux build, run both binaries from a new temporary directory.

```sh
repo_dir=$PWD
work_dir=$(mktemp -d)
(
  cd "$work_dir" || exit 1
  printf '10\n' | "$repo_dir/build/generate_file" &&
    "$repo_dir/build/sort_file"
)
```

The generated and sorted data are in `$work_dir/array.txt`.

```text
Before    9000 0007 0000 0007
After     0000 0007 0007 9000
```

The sorter validates a single line of four-digit numbers separated by single spaces.
It accepts an optional final space and LF or CRLF. Empty files are valid.
It first counts values from 0000 through 9999 in 10,000 64-bit counters (80 KB).
It then rewrites the records in order, preserving the suffix. This takes linear
time and fixed working memory. The 4 TB figure is a design goal from the exercise.
Tests use up to 50,000 records.

**Use disposable files.** Malformed input is rejected before writing starts.
An interrupted in-place write can leave a partly sorted file.

## Verification

[CI](.github/workflows/ci.yml) runs all 17 CTest cases on MSVC Debug and Release,
GCC Release and Clang Debug. Tests use the Python standard library and C++.
File tests run in temporary directories. To repeat the Linux sanitizer build locally,
use GCC or Clang.

```sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel 2
ctest --test-dir build-sanitized --output-on-failure
```

To add a program, register its sources with `exercise()` in [CMakeLists.txt](CMakeLists.txt)
and add a behavior check to [tests/examples.py](tests/examples.py).
See [SECURITY.md](SECURITY.md) for private reporting.

## Original assignments

| Session | Date | Assignment |
| --- | --- | --- |
| [01](01_2018.03.05/) | 2018-03-05 | Print a fixed message and the first ten Fibonacci numbers. List even numbers, odd numbers or multiples of seven up to a user-supplied limit. |
| [02](02_2018.03.07/) | 2018-03-07 | Find primes up to N and write an array sorting function. |
| [03](03_2018.03.12/) | 2018-03-12 | Move the sorting function into a separate file and build the program. |
| [04](04_2018.03.14/) | 2018-03-14 | Add a copy constructor to `Array`. |
| [05](05_2018.03.16/) | 2018-03-16 | Implement copy assignment for `Array`. |
| [06](06_2018.03.19/) | 2018-03-19 | Make a shared `x2` function accept a `Square` or `Rect` and return twice its area. |
| [08](08_2018.03.23/) | 2018-03-23 | Give a stack a copy constructor and copy assignment operator. |
| [09](09_2018.03.26/) | 2018-03-26 | Rewrite the C++98 stack as a C++17 class template. |
| [11](11_2018.03.30/) | 2018-03-30 | Generate a text file of four-digit numbers and sort it in place without copying the file or loading it all into memory. The exercise assumes a file as large as 4 TB. |
| 14 | 2018-04-06 | Design a console library application with persistent records for books, readers, loans and returns. Only the assignment description is available. |

The original schedule also lists sessions 07 (March 21), 10 (March 28), 12 (April 2), 13 (April 4) and 15 (April 9) without assignment descriptions or source files.
