#include "bubble_sort.h"

#include <utility>

void bubble_sort(std::vector<int>& values)
{
    for (auto end = values.size(); end > 1; --end) {
        bool changed = false;
        for (std::size_t i = 1; i < end; ++i) {
            if (values[i - 1] > values[i]) {
                std::swap(values[i - 1], values[i]);
                changed = true;
            }
        }
        if (!changed) break;
    }
}
