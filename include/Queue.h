// Queue.h
// Module 1 (Core linear structures) - Owner: Mahad Munir
// Linked FIFO queue with front and rear pointers.
//   enqueue / dequeue / peek ..... O(1)
//   contains / removeValue ....... O(n)
// Used for: the waitlist of every section, and Kahn's topological sort.
#ifndef QUEUE_H
#define QUEUE_H

#include "Node.h"

template <typename T>
class Queue {
private:
    Node<T>* front;
    Node<T>* rear;
    int count;

public:
    Queue() : front(nullptr), rear(nullptr), count(0) {}
    Queue(const Queue<T>&) = delete;
    Queue<T>& operator=(const Queue<T>&) = delete;

    ~Queue() { clear(); }

    void enqueue(const T& value) {
        Node<T>* n = new Node<T>(value);
        if (rear == nullptr) {
            front = rear = n;
        } else {
            rear->next = n;
            rear = n;
        }
        count++;
    }

    T dequeue() {
        if (front == nullptr) throw "Queue::dequeue on empty queue";
        Node<T>* old = front;
        T value = old->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete old;
        count--;
        return value;
    }

    T& peek() {
        if (front == nullptr) throw "Queue::peek on empty queue";
        return front->data;
    }

    // Removes the first element equal to value (a student leaving a waitlist).
    bool removeValue(const T& value) {
        Node<T>* prev = nullptr;
        Node<T>* cur = front;
        while (cur != nullptr && !(cur->data == value)) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;
        if (prev == nullptr) front = cur->next;
        else prev->next = cur->next;
        if (cur == rear) rear = prev;
        delete cur;
        count--;
        return true;
    }

    bool contains(const T& value) const {
        for (Node<T>* p = front; p != nullptr; p = p->next)
            if (p->data == value) return true;
        return false;
    }

    // 1-based position in the queue, or 0 if absent.
    int positionOf(const T& value) const {
        int pos = 1;
        for (Node<T>* p = front; p != nullptr; p = p->next, pos++)
            if (p->data == value) return pos;
        return 0;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    Node<T>* begin() const { return front; }

    void clear() {
        while (front != nullptr) {
            Node<T>* next = front->next;
            delete front;
            front = next;
        }
        rear = nullptr;
        count = 0;
    }
};

#endif
