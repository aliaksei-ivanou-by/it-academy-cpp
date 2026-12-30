#include "../09_2018.03.26/stack.h"
#include "stack_cases.h"

#include <string>

int main()
{
    Stack<std::string> strings;
    strings.push("first");
    strings.push("second");
    auto copy = strings;
    strings.clear();
    if (copy.pop() != "second" || copy.pop() != "first") return 1;
    return check_stack<Stack<int>>();
}
