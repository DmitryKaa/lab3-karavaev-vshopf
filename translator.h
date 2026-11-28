#pragma once
#include <iostream>
#include <string>
#include <stdexcept>

enum class types {
    number,
    operation,
    open_bracket,
    close_bracket
};

class Term {
protected:
    types type;
public:
    types get_type() const { return type; }
    virtual ~Term() {}
};

class Number : public Term {
    double value;
public:
    double get_value() const { return value; }
    Number(double val) { value = val; type = types::number; }
};

class Operation : public Term {
    char op;
    size_t priority;
public:
    char get_op() const { return op; }
    size_t get_priority() const { return priority; }
    Operation(char _op) {
        op = _op;
        if (op == '-' || op == '+') priority = 1;
        else if (op == '*' || op == '/') priority = 2;
        type = types::operation;
    }
};

class OpenBracket : public Term {
    char bracket;
public:
    OpenBracket(char b = '(') { bracket = b; type = types::open_bracket; }
    char get_bracket() const { return bracket; }
};

class CloseBracket : public Term {
    char bracket;
public:
    CloseBracket(char b = ')') { bracket = b; type = types::close_bracket; }
    char get_bracket() const { return bracket; }
};

template <class T>
class Vector {
    T* data; int sz; int cap;
public:
    Vector() { data = nullptr; sz = 0; cap = 0; }
    ~Vector() { delete[] data; }
    void push_back(T value) {
        if (sz == cap) {
            cap = (cap == 0) ? 1 : cap * 2;
            T* nd = new T[cap];
            for (int i = 0; i < sz; i++) nd[i] = data[i];
            delete[] data; data = nd;
        }
        data[sz++] = value;
    }
    T pop_back() {
        if (sz == 0) throw std::runtime_error("Vector is empty");
        return data[--sz];
    }
    T get(int index) const {
        if (index < 0 || index >= sz) throw std::out_of_range("Index out of range");
        return data[index];
    }
    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
};

template <class T>
class Stack {
    Vector<T> vec;
public:
    void push(T value) { vec.push_back(value); }
    T pop() { return vec.pop_back(); }
    T top() const {
        if (vec.isEmpty()) throw std::runtime_error("Stack is empty");
        return vec.get(vec.getSize() - 1);
    }
    bool isEmpty() const { return vec.isEmpty(); }
    int getSize() const { return vec.getSize(); }
};

template <class T>
class Queue {
    Stack<T> stack1, stack2; int sz;
public:
    Queue() : sz(0) {}
    void enqueue(T value) { stack1.push(value); sz++; }
    T dequeue() {
        if (isEmpty()) throw std::runtime_error("Queue is empty");
        if (stack2.isEmpty()) {
            while (!stack1.isEmpty()) stack2.push(stack1.pop());
        }
        sz--;
        return stack2.pop();
    }
    bool isEmpty() const { return sz == 0; }
    int getSize() const { return sz; }
};

class Translator {
    std::string expression;
    Vector<Term*> terms;
    Vector<Term*> polish_notation;
public:
    Translator(const std::string& expr) { expression = expr; }
    ~Translator() {
        for (int i = 0; i < terms.getSize(); i++) delete terms.get(i);
    }

    void expression_to_terms() {
        int status = 0; std::string N;
        for (size_t i = 0; i < expression.size(); i++) {
            char c = expression[i];
            if (status == 0) {
                if (c == '(') terms.push_back(new OpenBracket(c));
                else if (c == ')') terms.push_back(new CloseBracket(c));
                else if (c == '+' || c == '-' || c == '*' || c == '/') terms.push_back(new Operation(c));
                else if ((c >= '0' && c <= '9') || c == '.') { N = c; status = 1; }
            }
            else {
                if ((c >= '0' && c <= '9') || c == '.') N += c;
                else {
                    terms.push_back(new Number(std::stod(N)));
                    N.clear(); status = 0; i--;
                }
            }
        }
        if (status == 1 && !N.empty()) terms.push_back(new Number(std::stod(N)));
    }

    int syntax_analysis() {
        Stack<char> bs;
        for (int i = 0; i < terms.getSize(); i++) {
            types t = terms.get(i)->get_type();
            if (t == types::open_bracket) bs.push('(');
            else if (t == types::close_bracket) {
                if (bs.isEmpty()) return 1;
                bs.pop();
            }
        }
        if (!bs.isEmpty()) return 1;
        if (terms.getSize() == 0) return 1;
        types first = terms.get(0)->get_type();
        if (first == types::close_bracket || first == types::operation) return 1;
        for (int i = 1; i < terms.getSize(); i++) {
            types prev = terms.get(i - 1)->get_type();
            types curr = terms.get(i)->get_type();
            bool ok = false;
            if (prev == types::number && (curr == types::operation || curr == types::close_bracket)) ok = true;
            if (prev == types::open_bracket && (curr == types::number || curr == types::open_bracket)) ok = true;
            if (prev == types::close_bracket && (curr == types::operation || curr == types::close_bracket)) ok = true;
            if (prev == types::operation && (curr == types::number || curr == types::open_bracket)) ok = true;
            if (!ok) return 1;
        }
        return 0;
    }

    void convert_to_polish_notation() {
        Stack<Term*> st;
        for (int i = 0; i < terms.getSize(); i++) {
            Term* t = terms.get(i);
            types tp = t->get_type();
            if (tp == types::number) polish_notation.push_back(t);
            else if (tp == types::open_bracket) st.push(t);
            else if (tp == types::close_bracket) {
                while (!st.isEmpty() && st.top()->get_type() != types::open_bracket) {
                    polish_notation.push_back(st.top()); st.pop();
                }
                if (!st.isEmpty()) st.pop();
            }
            else {
                Operation* cur = (Operation*)t;
                while (!st.isEmpty() && st.top()->get_type() == types::operation &&
                    ((Operation*)st.top())->get_priority() >= cur->get_priority()) {
                    polish_notation.push_back(st.top()); st.pop();
                }
                st.push(t);
            }
        }
        while (!st.isEmpty()) { polish_notation.push_back(st.top()); st.pop(); }
    }

    double calculate() {
        Stack<double> st;
        for (int i = 0; i < polish_notation.getSize(); i++) {
            Term* t = polish_notation.get(i);
            if (t->get_type() == types::number) st.push(((Number*)t)->get_value());
            else {
                double b = st.top(); st.pop();
                double a = st.top(); st.pop();
                char op = ((Operation*)t)->get_op();
                double r = 0;
                if (op == '+') r = a + b;
                else if (op == '-') r = a - b;
                else if (op == '*') r = a * b;
                else if (op == '/') { if (b == 0) throw std::runtime_error("Division by zero"); r = a / b; }
                st.push(r);
            }
        }
        return st.top();
    }

    void print_polish_notation() {
        for (int i = 0; i < polish_notation.getSize(); i++) {
            Term* t = polish_notation.get(i);
            if (t->get_type() == types::number) std::cout << ((Number*)t)->get_value() << " ";
            else if (t->get_type() == types::operation) std::cout << ((Operation*)t)->get_op() << " ";
        }
        std::cout << std::endl;
    }

    int getTermsSize() const { return terms.getSize(); }
    types getTermType(int i) const { return terms.get(i)->get_type(); }
};