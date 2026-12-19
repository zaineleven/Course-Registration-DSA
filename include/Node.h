// Node.h
// Module 1 (Core linear structures) - Owner: Mahad Munir
// A single link used by LinkedList<T>, Queue<T> and Stack<T>.
#ifndef NODE_H
#define NODE_H

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;

    explicit Node(const T& value) : data(value), next(nullptr) {}

    // The node never deletes "next": the owning container frees nodes one by
    // one in a loop, which avoids deep recursion on long lists.
    ~Node() {}
};

#endif
