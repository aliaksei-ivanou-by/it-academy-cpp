#include "../04_2018.03.14/array.h"

#include <type_traits>

int main()
{
    static_assert(!std::is_copy_assignable_v<Array>);
    Array original(2);
    original[1] = 9;
    Array copy(original);
    original[1] = 7;
    if (copy[0] != 0 || copy[1] != 9) return 1;
    try {
        copy[2] = 0;
        return 1;
    } catch (const std::out_of_range&) {}
}
