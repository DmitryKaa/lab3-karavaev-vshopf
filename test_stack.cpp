#include "translator.h"

int main() {
    std::cout << "=== Test Stack ===" << std::endl;

    Stack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);

    std::cout << "Size: " << s.getSize() << std::endl;
    std::cout << "Top: " << s.top() << std::endl;

    int popped = s.pop();
    std::cout << "Popped: " << popped << std::endl;
    std::cout << "Size after pop: " << s.getSize() << std::endl;
    std::cout << "New top: " << s.top() << std::endl;

    // Проверка стека для скобок (как в лексическом анализаторе)
    Stack<char> bracketStack;
    bracketStack.push('(');
    bracketStack.push('[');
    std::cout << "\nBracket stack top: " << bracketStack.top() << std::endl;
    bracketStack.pop();
    std::cout << "After pop, top: " << bracketStack.top() << std::endl;

    // Проверка на пустой стек
    Stack<int> emptyStack;
    std::cout << "\nEmpty stack isEmpty: " << (emptyStack.isEmpty() ? "yes" : "no") << std::endl;

    std::cout << "\nStack test passed!" << std::endl;
    return 0;
}