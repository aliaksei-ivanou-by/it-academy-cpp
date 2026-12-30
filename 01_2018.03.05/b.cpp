#include <iostream>

int main()
{
    int current = 0;
    int next = 1;
    for (int i = 0; i < 10; ++i) {
        std::cout << current << '\n';
        const int sum = current + next;
        current = next;
        next = sum;
    }
}
