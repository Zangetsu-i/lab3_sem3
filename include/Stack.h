#ifndef STACK_H
#define STACK_H

#include "labhead.h"
#include <stdexcept>
#include <iostream>
#include <vector>
#include <fstream>

namespace DataStructures {

class Stack {
private:
    struct Node {
        Item  data;
        Node* next;
        explicit Node(Item d) : data(d), next(nullptr) {}
    };

    Node* topNode;
    int   stackSize;

    void clearNodes() {
        Node* cur = topNode;
        while (cur != nullptr) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        topNode   = nullptr;
        stackSize = 0;
    }

    void copyFrom(const Stack& other) {
        if (other.topNode == nullptr) {
            topNode   = nullptr;
            stackSize = 0;
            return;
        }
        // копируем вектором значений, чтобы сохранить порядок
        std::vector<Item> vals;
        Node* cur = other.topNode;
        while (cur != nullptr) {
            vals.push_back(cur->data);
            cur = cur->next;
        }
        // в other.topNode вершина — последний добавленный;
        // чтобы получить такой же порядок, вставляем с конца
        for (auto it = vals.rbegin(); it != vals.rend(); ++it) {
            push(*it);
        }
    }

public:
    Stack() : topNode(nullptr), stackSize(0) {}

    ~Stack() {
        clearNodes();
    }

    Stack(const Stack& other) : topNode(nullptr), stackSize(0) {
        copyFrom(other);
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            clearNodes();
            copyFrom(other);
        }
        return *this;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    int size() const {
        return stackSize;
    }

    void clear() {
        clearNodes();
    }

    void push(Item value) {
        Node* n  = new Node(value);
        n->next  = topNode;
        topNode  = n;
        ++stackSize;
    }

    Item pop() {
        if (topNode == nullptr) {
            throw std::runtime_error("Stack is empty");
        }
        Item v = topNode->data;
        Node* tmp = topNode;
        topNode = topNode->next;
        delete tmp;
        --stackSize;
        return v;
    }

    Item peek() const {
        if (topNode == nullptr) {
            throw std::runtime_error("Stack is empty");
        }
        return topNode->data;
    }

    bool search(Item value) const {
        Node* cur = topNode;
        while (cur != nullptr) {
            if (cur->data == value) return true;
            cur = cur->next;
        }
        return false;
    }

    void print() const {
        Node* cur = topNode;
        while (cur != nullptr) {
            std::cout << cur->data << " ";
            cur = cur->next;
        }
        std::cout << std::endl;
    }

    // бинарная сериализация: сначала размер, затем элементы сверху вниз
    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&stackSize), sizeof(stackSize));
        Node* cur = topNode;
        while (cur != nullptr) {
            out.write(reinterpret_cast<const char*>(&cur->data), sizeof(Item));
            cur = cur->next;
        }
    }

    void deserializeBinary(std::ifstream& in) {
        clearNodes();
        int count = 0;
        in.read(reinterpret_cast<char*>(&count), sizeof(count));
        // читаем во временный массив, чтобы сохранить порядок
        std::vector<Item> vals(count);
        for (int i = 0; i < count; ++i) {
            in.read(reinterpret_cast<char*>(&vals[i]), sizeof(Item));
        }
        for (int i = count - 1; i >= 0; --i) {
            push(vals[i]);
        }
    }

    void serializeText(std::ofstream& out) const {
        out << stackSize << "\n";
        Node* cur = topNode;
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
        std::vector<Item> vals(count);
        for (int i = 0; i < count; ++i) {
            in >> vals[i];
        }
        for (int i = count - 1; i >= 0; --i) {
            push(vals[i]);
        }
    }
};

} // namespace DataStructures

#endif // STACK_H
