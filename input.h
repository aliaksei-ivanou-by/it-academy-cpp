#pragma once

#include <iostream>
#include <sstream>
#include <string>

// Consume a single line so an interactive user need not send EOF.
template<class Integer>
bool read_integer(Integer& value)
{
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream input(line);
    if (!(input >> value)) return false;
    input >> std::ws;
    return input.eof();
}
