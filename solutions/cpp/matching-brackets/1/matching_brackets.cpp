#include "matching_brackets.h"

namespace matching_brackets {

// TODO: add your solution here
bool check(const std::string& input) {
    std::stack<char> stack;
    for (char c : input) {
        if (c == '(' || c == '{' || c == '[') {
            stack.push(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (stack.empty()) {
                return false;
            }
            char top = stack.top();
            stack.pop();
            if ((c == ')' && top != '(') ||
                (c == '}' && top != '{') ||
                (c == ']' && top != '[')) {
                return false;
            }
        }
    }
    return stack.empty();
}
}  // namespace matching_brackets
