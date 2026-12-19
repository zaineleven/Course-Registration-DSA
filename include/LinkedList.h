// LinkedList.h
// Module 1 (Core linear structures) - Owner: Mahad Munir
// Singly linked list with head and tail pointers.
//   pushFront / pushBack ........ O(1)
//   contains / find / removeValue O(n)
//   getAt ....................... O(n)
// Used for: graph adjacency lists, section rosters, a student's completed
// and enrolled courses, and the cycle path returned by cycle detection.
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // Deep copy, so two lists never share (and double-delete) nodes.
    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), count(0) {
        for (Node<T>* p = other.head; p != nullptr; p = p->next) pushBack(p->data);
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clear();
            for (Node<T>* p = other.head; p != nullptr; p = p->next) pushBack(p->data);
        }
        return *this;
    }

    ~LinkedList() { clear(); }

    void pushFront(const T& value) {
        Node<T>* n = new Node<T>(value);
        n->next = head;
        head = n;
        if (tail == nullptr) tail = n;
        count++;
    }

    void pushBack(const T& value) {
        Node<T>* n = new Node<T>(value);
        if (tail == nullptr) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        count++;
    }

    // Removes the first node equal to value. Returns false if not found.
    bool removeValue(const T& value) {
        Node<T>* prev = nullptr;
        Node<T>* cur = head;
        while (cur != nullptr && !(cur->data == value)) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;
        if (prev == nullptr) head = cur->next;
        else prev->next = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        count--;
        return true;
    }

    bool contains(const T& value) const {
        for (Node<T>* p = head; p != nullptr; p = p->next)
            if (p->data == value) return true;
        return false;
    }

    // Pointer to the stored element equal to value, or nullptr.
    T* find(const T& value) {
        for (Node<T>* p = head; p != nullptr; p = p->next)
            if (p->data == value) return &p->data;
        return nullptr;
    }

    T& getAt(int i) {
        if (i < 0 || i >= count) throw "LinkedList::getAt index out of range";
        Node<T>* p = head;
        for (int k = 0; k < i; k++) p = p->next;
        return p->data;
    }

    const T& getAt(int i) const {
        if (i < 0 || i >= count) throw "LinkedList::getAt index out of range";
        Node<T>* p = head;
        for (int k = 0; k < i; k++) p = p->next;
        return p->data;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // First node, for read-only traversal: for (p = list.begin(); p; p = p->next)
    Node<T>* begin() const { return head; }

    void clear() {
        while (head != nullptr) {
            Node<T>* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif
