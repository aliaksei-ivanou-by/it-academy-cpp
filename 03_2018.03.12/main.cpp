#include "../input.h"

#include "bubble_sort.h"

#include <iostream>
#include <random>

void print(const std::vector<int>& values)
{
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    int size;
    if (!read_integer(size) || size < 0 || size > 10000) {
        std::cerr << "Enter an array size from 0 to 10000.\n";
        return 1;
    }
    std::vector<int> values(size);
    std::mt19937 engine(2018);
    std::uniform_int_distribution<int> sample(0, 999);
    for (int& value : values) value = sample(engine);

    std::cout << "Unsorted:";
    print(values);
    bubble_sort(values);
    std::cout << "Sorted:";
    print(values);
}
