# IT Academy C++ Exercises

This archive follows the 2018 IT Academy C++ course from basic console programs to templates and file processing. The dates below follow the original assignment list. Links open the source files available for each session.

## Exercises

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

## Building an exercise

Each program has its own entry point. Choose one exercise and compile it separately. For example, from the repository root with a C++ compiler available as `g++`:

```sh
g++ -std=c++17 01_2018.03.05/a.cpp -o first-program
./first-program
```

Some exercises use platform-specific headers or compiler extensions. Sessions 03 and 11 include helper `.cpp` files directly, so compiling those helpers separately can cause duplicate definitions.

For session 11, build the generator and sorter as separate executables. Use a disposable working directory and a small sample. The generator overwrites `array.txt` in the working directory.
