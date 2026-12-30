#include "../input.h"

#include <iostream>
#include <string_view>

int main(int argc, char** argv)
{
    const std::string_view mode = argc > 1 ? argv[1] : "all";
    int limit;
    if (argc > 2 || (mode != "all" && mode != "even" && mode != "odd" && mode != "seven")
        || !read_integer(limit) || limit < 0) {
        std::cerr << "Choose all, even, odd or seven and enter a non-negative limit.\n";
        return 1;
    }

    for (int i = 0; i < limit; ++i) {
        if (mode == "all" || (mode == "even" && i % 2 == 0)
            || (mode == "odd" && i % 2 != 0) || (mode == "seven" && i % 7 == 0)) {
            std::cout << i << '\n';
        }
    }
}
