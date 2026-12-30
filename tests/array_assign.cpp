#include "../05_2018.03.16/array.h"

int main()
{
    Array a(2), b(1);
    a[1] = 42;
    const auto& alias = a;
    a = alias;
    if (a[1] != 42 || &(b = a) != &b) return 1;
    a[1] = 0;
    if (b[1] != 42) return 1;
    b = Array(0);
    try {
        b[0] = 1;
        return 1;
    } catch (const std::out_of_range&) {}
}
