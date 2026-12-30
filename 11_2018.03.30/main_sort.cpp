#include <array>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <iostream>

using Counts = std::array<std::uint64_t, 10000>;

// Accept both the original trailing space and the new generator's final newline.
bool count_records(std::istream& input, Counts& counts)
{
    while (true) {
        const int first = input.peek();
        if (first == '\n' || first == '\r' || first == EOF) break;

        unsigned value = 0;
        for (int digit = 0; digit < 4; ++digit) {
            const int c = input.get();
            if (c < '0' || c > '9') return false;
            value = value * 10 + (c - '0');
        }
        ++counts[value];
        if (input.peek() != ' ') break;
        input.get();
    }

    if (!input.eof() && input.peek() == '\r') {
        input.get();
        if (input.peek() != '\n') return false;
    }
    if (!input.eof() && input.peek() == '\n') input.get();
    if (!input.eof() && input.peek() != EOF) return false;
    return input.eof() && !input.bad();
}

int main()
{
    std::fstream file("array.txt", std::ios::in | std::ios::out | std::ios::binary);
    if (!file) {
        std::cerr << "Cannot open array.txt for reading and writing.\n";
        return 1;
    }
    Counts counts{};
    if (!count_records(file, counts)) {
        std::cerr << "Expected four-digit records separated by single spaces.\n";
        return 1;
    }

    // Replacing only the records and their separators preserves the suffix.
    file.clear();
    file.seekp(0);
    bool first = true;
    for (std::size_t value = 0; value < counts.size(); ++value) {
        if (!counts[value]) continue;
        char record[] = " 0000";
        auto number = value;
        for (int i = 4; i > 0; --i) {
            record[i] = static_cast<char>('0' + number % 10);
            number /= 10;
        }
        for (std::uint64_t i = 0; i < counts[value] && file; ++i) {
            file.write(record + (first ? 1 : 0), first ? 4 : 5);
            first = false;
        }
    }
    file.close();
    if (!file) {
        std::cerr << "Write failed. The file may be partially sorted.\n";
        return 1;
    }
}
