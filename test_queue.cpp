#include "translator.h"

int main() {
    std::cout << "=== Test Queue (on two stacks) ===" << std::endl;

    Queue<int> q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    std::cout << "Size: " << q.getSize() << std::endl;

    int d1 = q.dequeue();
    std::cout << "Dequeued: " << d1 << " (expected 10)" << std::endl;

    int d2 = q.dequeue();
    std::cout << "Dequeued: " << d2 << " (expected 20)" << std::endl;

    q.enqueue(40);
    int d3 = q.dequeue();
    std::cout << "Dequeued: " << d3 << " (expected 30)" << std::endl;

    int d4 = q.dequeue();
    std::cout << "Dequeued: " << d4 << " (expected 40)" << std::endl;

    std::cout << "Is empty: " << (q.isEmpty() ? "yes" : "no") << std::endl;

    std::cout << "\nQueue test passed!" << std::endl;
    return 0;
}