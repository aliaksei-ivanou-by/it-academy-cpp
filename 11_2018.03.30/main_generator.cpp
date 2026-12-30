#include "../input.h"

#include <cstdio>
#include <iostream>
#include <random>

int main()
{
    long long count;
    if (!read_integer(count) || count < 0) {
        std::cerr << "Enter a non-negative record count.\n";
        return 1;
    }

    // Exclusive creation protects files from earlier runs.
    auto* file = std::fopen("array.txt", "wbx");
    if (!file) {
        std::cerr << "Cannot create array.txt. Use an empty working directory.\n";
        return 1;
    }
    std::mt19937 engine(2018);
    std::uniform_int_distribution<int> sample(0, 9999);
    bool ok = true;
    for (long long i = 0; i < count; ++i) {
        if (std::fprintf(file, "%04d%c", sample(engine), i + 1 == count ? '\n' : ' ') < 0) {
            ok = false;
            break;
        }
    }
    if (std::fclose(file) != 0 || !ok) {
        std::cerr << "Write failed. The generated file may be incomplete.\n";
        return 1;
    }
}
