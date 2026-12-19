// Stack.h
// Module 1 (Core linear structures) - Owner: Mahad Munir
// Linked LIFO stack.  push / pop / peek are all O(1).
// Used for: iterative DFS in cycle detection and reversing the cycle path.
#ifndef STACK_H
#define STACK_H

#include "Node.h"

template <typename T>
class Stack {
private:
    Node<T>* top;
    int count;

public:
    Stack() : top(nullptr), count(0) {}
    Stack(const Stack<T>&) = delete;
    Stack<T>& operator=(const Stack<T>&) = delete;

    ~Stack() { clear(); }

    void push(const T& value) {
        Node<T>* n = new Node<T>(value);
        n->next = top;
        top = n;
        count++;
    }

    T pop() {
        if (top == nullptr) throw "Stack::pop on empty stack";
        Node<T>* old = top;
        T value = old->data;
        top = top->next;
        delete old;
        count--;
        return value;
    }

    T& peek() {
        if (top == nullptr) throw "Stack::peek on empty stack";
        return top->data;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void clear() {
        while (top != nullptr) {
            Node<T>* next = top->next;
            delete top;
            top = next;
        }
        count = 0;
    }
};

#endif
