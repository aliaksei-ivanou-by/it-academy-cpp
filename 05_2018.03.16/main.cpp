#include "array.h"

#include <iostream>

int main()
{
    Array original(5);
    for (int i = 0; i < 5; ++i) original[i] = i + 1;
    Array copy(2);
    copy = original;
    for (int i = 0; i < 5; ++i) original[i] = i * 5 + 1;

    std::cout << "Original:";
    for (int i = 0; i < 5; ++i) std::cout << ' ' << original[i];
    std::cout << "\nCopy:";
    for (int i = 0; i < 5; ++i) std::cout << ' ' << copy[i];
    std::cout << '\n';
}
