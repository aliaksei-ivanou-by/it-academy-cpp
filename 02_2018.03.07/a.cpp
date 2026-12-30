#include "../input.h"

#include <iostream>

bool is_prime(int value)
{
    for (int divisor = 2; divisor <= value / divisor; ++divisor) {
        if (value % divisor == 0) return false;
    }
    return value >= 2;
}

int main()
{
    int limit;
    if (!read_integer(limit) || limit < 0) {
        std::cerr << "Enter a non-negative integer.\n";
        return 1;
    }
    for (int i = 1; i < limit; ++i) {
        if (is_prime(i + 1)) std::cout << i + 1 << '\n';
    }
}
