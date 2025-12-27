#ifndef FORWARDLIST_H
#define FORWARDLIST_H

#include "labhead.h"
#include <stdexcept>
#include <iostream>
#include <fstream>

namespace DataStructures {

class ForwardList {
private:
    struct Node {
        Item  data;
        Node* next;
        explicit Node(Item d) : data(d), next(nullptr) {}
    };

    Node* head;
    int   listSize;

    void copyFrom(const ForwardList& other) {
        if (other.head == nullptr) {
            head     = nullptr;
            listSize = 0;
            return;
        }
        // копируем по порядку
        head = new Node(other.head->data);
        Node* curThis  = head;
        Node* curOther = other.head->next;
        while (curOther != nullptr) {
            curThis->next = new Node(curOther->data);
            curThis       = curThis->next;
            curOther      = curOther->next;
        }
        listSize = other.listSize;
    }

    void clearNodes() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head     = nullptr;
        listSize = 0;
    }

public:
    ForwardList() : head(nullptr), listSize(0) {}

    ~ForwardList() {
        clearNodes();
    }

    // copy ctor
    ForwardList(const ForwardList& other) : head(nullptr), listSize(0) {
        copyFrom(other);
    }

    // assignment
    ForwardList& operator=(const ForwardList& other) {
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

    // ---- модификации ----

    void addFront(Item value) {
        Node* n = new Node(value);
        n->next = head;
        head    = n;
        ++listSize;
    }

    void addBack(Item value) {
        Node* n = new Node(value);
        if (head == nullptr) {
            head = n;
        } else {
            Node* cur = head;
            while (cur->next != nullptr) {
                cur = cur->next;
            }
            cur->next = n;
        }
        ++listSize;
    }

    // вставить перед первым узлом с данными = beforeValue
    void addBefore(Item beforeValue, Item newValue) {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }

        if (head->data == beforeValue) {
            addFront(newValue);
            return;
        }

        Node* cur = head;
        while (cur->next != nullptr && cur->next->data != beforeValue) {
            cur = cur->next;
        }
        if (cur->next == nullptr) {
            throw std::runtime_error("Value to insert before not found");
        }

        Node* n  = new Node(newValue);
        n->next  = cur->next;
        cur->next = n;
        ++listSize;
    }

    // вставить после первого узла с данными = afterValue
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

        Node* n  = new Node(newValue);
        n->next  = cur->next;
        cur->next = n;
        ++listSize;
    }

    void deleteFront() {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        Node* tmp = head;
        head = head->next;
        delete tmp;
        --listSize;
    }

    void deleteBack() {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            listSize = 0;
            return;
        }
        Node* cur = head;
        while (cur->next->next != nullptr) {
            cur = cur->next;
        }
        delete cur->next;
        cur->next = nullptr;
        --listSize;
    }

    // удалить первое вхождение value
    void deleteValue(Item value) {
        if (head == nullptr) {
            throw std::runtime_error("List is empty");
        }
        if (head->data == value) {
            deleteFront();
            return;
        }
        Node* cur = head;
        while (cur->next != nullptr && cur->next->data != value) {
            cur = cur->next;
        }
        if (cur->next == nullptr) {
            throw std::runtime_error("Value not found");
        }
        Node* tmp = cur->next;
        cur->next = cur->next->next;
        delete tmp;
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

    void print() const {
        Node* cur = head;
        while (cur != nullptr) {
            std::cout << cur->data << " ";
            cur = cur->next;
        }
        std::cout << std::endl;
    }

    // ---- сериализация ----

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

#endif // FORWARDLIST_H
