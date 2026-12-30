#pragma once

#include <stdexcept>

template<class S>
int check_stack()
{
    S stack;
    S empty(stack);
    try {
        empty.pop();
        return 1;
    } catch (const std::underflow_error&) {}

    stack.push(1);
    stack.push(2);
    const auto& alias = stack;
    stack = alias;
    S copy(stack);
    empty = stack;
    if (stack.counter() != 2 || stack.pop() != 2 || stack.pop() != 1) return 1;
    if (copy.pop() != 2 || empty.pop() != 2) return 1;
    empty = stack;
    if (empty.counter() || copy.pop() != 1) return 1;
    for (int i = 0; i < 50000; ++i) stack.push(i);
    stack.clear();
    stack.clear();
    stack.push(7);
    return stack.pop() == 7 && stack.counter() == 0 ? 0 : 1;
}
