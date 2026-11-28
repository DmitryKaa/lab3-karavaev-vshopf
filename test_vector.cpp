#include "translator.h"

int main() {
    std::cout << "=== Test Vector ===" << std::endl;

    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    std::cout << "Size: " << v.getSize() << std::endl;
    std::cout << "Element 0: " << v.get(0) << std::endl;
    std::cout << "Element 1: " << v.get(1) << std::endl;
    std::cout << "Element 2: " << v.get(2) << std::endl;

    int popped = v.pop_back();
    std::cout << "Popped: " << popped << std::endl;
    std::cout << "Size after pop: " << v.getSize() << std::endl;

    Vector<Term*> terms;
    terms.push_back(new Number(5));
    terms.push_back(new Operation('+'));
    terms.push_back(new Number(3));

    std::cout << "\nVector<Term*> size: " << terms.getSize() << std::endl;
    std::cout << "Type of element 0: " << (int)terms.get(0)->get_type() << std::endl;

    for (int i = 0; i < terms.getSize(); i++)
        delete terms.get(i);

    std::cout << "\nVector test passed!" << std::endl;
    return 0;
}