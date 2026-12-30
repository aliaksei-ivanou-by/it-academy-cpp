#include "stack.h"

#include <iostream>

void print(Stack& stack)
{
    while (stack.counter()) std::cout << ' ' << stack.pop();
    std::cout << '\n';
}

int main()
{
    Stack first, second;
    for (int i = 4; i > 0; --i) first.push(i);
    second.push(40);
    second.push(30);
    second.push(20);
    second.push(10);

    Stack copy(first);
    first = second;
    std::cout << "Source:";
    print(second);
    std::cout << "Assigned:";
    print(first);
    std::cout << "Copy:";
    print(copy);
}
