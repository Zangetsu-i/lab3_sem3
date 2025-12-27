#ifndef LIST_H
#define LIST_H

#include "labhead.h"
#include <stdexcept>
#include <iostream>
#include <fstream>

namespace DataStructures {

class DoublyLinkedList {
private:
    struct Node {
        Item  data;
        Node* prev;
        Node* next;
        explicit Node(Item d) : data(d), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int   listSize;

    void clearNodes() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head = tail = nullptr;
        listSize    = 0;
    }

    void copyFrom(const DoublyLinkedList& other) {
        Node* cur = other.head;
        while (cur != nullptr) {
            addBack(cur->data);
            cur = cur->next;
        }
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), listSize(0) {}

    ~DoublyLinkedList() {
        clearNodes();
    }

    DoublyLinkedList(const DoublyLinkedList& other)
        : head(nullptr), tail(nullptr), listSize(0)
    {
        copyFrom(other);
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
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
        return listSize;
    }

    void clear() {
        clearNodes();
    }

    // -------- вставки --------

    void addFront(Item value) {
        Node* n = new Node(value);
        n->next = head;
        if (head != nullptr) {
            head->prev = n;
        } else {
            tail = n;
        }
        head = n;
        ++listSize;
    }

    void addBack(Item value) {
        Node* n = new Node(value);
        n->prev = tail;
        if (tail != nullptr) {
            tail->next = n;
        } else {
            head = n;
        }
        tail = n;
        ++listSize;
    }

    // добавить перед первым узлом с data == beforeValue
    void addBefore(Item beforeValue, Item newValue) {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* cur = head;
        while (cur != nullptr && cur->data != beforeValue) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            throw std::runtime_error("Value to insert before not found");
        }
        if (cur == head) {
            addFront(newValue);
            return;
        }
        Node* n  = new Node(newValue);
        n->next  = cur;
        n->prev  = cur->prev;
        cur->prev->next = n;
        cur->prev       = n;
        ++listSize;
    }

    // добавить после первого узла с data == afterValue
    void addAfter(Item afterValue, Item newValue) {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* cur = head;
        while (cur != nullptr && cur->data != afterValue) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            throw std::runtime_error("Value to insert after not found");
        }
        if (cur == tail) {
            addBack(newValue);
            return;
        }
        Node* n  = new Node(newValue);
        n->prev  = cur;
        n->next  = cur->next;
        cur->next->prev = n;
        cur->next       = n;
        ++listSize;
    }

    // -------- удаления --------

    void deleteFront() {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* tmp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete tmp;
        --listSize;
    }

    void deleteBack() {
        if (tail == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* tmp = tail;
        tail = tail->prev;
        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete tmp;
        --listSize;
    }

    // удалить первое вхождение value
    void deleteValue(Item value) {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* cur = head;
        while (cur != nullptr && cur->data != value) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            throw std::runtime_error("Value not found");
        }
        if (cur == head) {
            deleteFront();
            return;
        }
        if (cur == tail) {
            deleteBack();
            return;
        }
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
        delete cur;
        --listSize;
    }

    bool search(Item value) const {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data == value) return true;
            cur = cur->next;
        }
        return false;
    }

    // -------- вывод --------

    void print() const {
        Node* cur = head;
        while (cur != nullptr) {
            std::cout << cur->data << " ";
            cur = cur->next;
        }
        std::cout << std::endl;
    }

    void printReverse() const {
        Node* cur = tail;
        while (cur != nullptr) {
            std::cout << cur->data << " ";
            cur = cur->prev;
        }
        std::cout << std::endl;
    }

    // -------- сериализация --------

    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&listSize), sizeof(listSize));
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
            addBack(v);
        }
    }

    void serializeText(std::ofstream& out) const {
        out << listSize << "\n";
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
            addBack(v);
        }
    }
};

} // namespace DataStructures

#endif // LIST_H