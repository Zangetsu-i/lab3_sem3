#ifndef QUEUE_H
#define QUEUE_H

#include "labhead.h"
#include <stdexcept>
#include <iostream>
#include <fstream>

namespace DataStructures {

class Queue {
private:
    struct Node {
        Item  data;
        Node* next;
        explicit Node(Item d) : data(d), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int   queueSize;

    void clearNodes() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head = tail = nullptr;
        queueSize    = 0;
    }

    void copyFrom(const Queue& other) {
        Node* cur = other.head;
        while (cur != nullptr) {
            enqueue(cur->data);
            cur = cur->next;
        }
    }

public:
    Queue() : head(nullptr), tail(nullptr), queueSize(0) {}

    ~Queue() {
        clearNodes();
    }

    Queue(const Queue& other) : head(nullptr), tail(nullptr), queueSize(0) {
        copyFrom(other);
    }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            clearNodes();
            copyFrom(other);
        }
        return *this;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return queueSize;
    }

    void clear() {
        clearNodes();
    }

    void enqueue(Item value) {
        Node* n = new Node(value);
        if (tail == nullptr) {
            head = tail = n;
        } else {
            tail->next = n;
            tail       = n;
        }
        ++queueSize;
    }

    Item dequeue() {
        if (head == nullptr) {
            throw std::runtime_error("Queue is empty");
        }
        Item v = head->data;
        Node* tmp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete tmp;
        --queueSize;
        return v;
    }

    Item peek() const {
        if (head == nullptr) {
            throw std::runtime_error("Queue is empty");
        }
        return head->data;
    }

    bool search(Item value) const {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data == value) return true;
            cur = cur->next;
        }
        return false;
    }

    void print() const {
        Node* cur = head;
        while (cur != nullptr) {
            std::cout << cur->data << " ";
            cur = cur->next;
        }
        std::cout << std::endl;
    }

    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&queueSize), sizeof(queueSize));
        Node* cur = head;
        while (cur != nullptr) {
            out.write(reinterpret_cast<const char*>(&cur->data), sizeof(Item));
            cur = cur->next;
        }
    }

    void deserializeBinary(std::ifstream& in) {
        clearNodes();
        int count = 0;
        in.read(reinterpret_cast<char*>(&count), sizeof(count));
        for (int i = 0; i < count; ++i) {
            Item v;
            in.read(reinterpret_cast<char*>(&v), sizeof(Item));
            enqueue(v);
        }
    }

    void serializeText(std::ofstream& out) const {
        out << queueSize << "\n";
        Node* cur = head;
        while (cur != nullptr) {
            out << cur->data << " ";
            cur = cur->next;
        }
        out << "\n";
    }

    void deserializeText(std::ifstream& in) {
        clearNodes();
        int count = 0;
        in >> count;
        for (int i = 0; i < count; ++i) {
            Item v;
            in >> v;
            enqueue(v);
        }
    }
};

} // namespace DataStructures

#endif // QUEUE_H