#ifndef ARRAY_H
#define ARRAY_H

#include "labhead.h"
#include <stdexcept>
#include <iostream>

namespace DataStructures {

class Array {
private:
    Item* arr;
    int   currentIndex;
    int   capacity;

    void resize(int newCapacity) {
        if (newCapacity <= 0) {
            throw std::invalid_argument("newCapacity must be positive");
        }
        Item* newArr = new Item[newCapacity];
        for (int i = 0; i < currentIndex; ++i) {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr      = newArr;
        capacity = newCapacity;
    }

public:
    Array(int initialCapacity = 10)
        : arr(nullptr),
          currentIndex(0),
          capacity(initialCapacity)
    {
        if (capacity <= 0) {
            capacity = 10;
        }
        arr = new Item[capacity];
        for (int i = 0; i < capacity; ++i) {
            arr[i] = 0;
        }
    }

    ~Array() {
        delete[] arr;
    }

    // Copy constructor
    Array(const Array& other)
        : arr(nullptr),
          currentIndex(other.currentIndex),
          capacity(other.capacity)
    {
        arr = new Item[capacity];
        for (int i = 0; i < currentIndex; ++i) {
            arr[i] = other.arr[i];
        }
    }

    // Assignment operator
    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] arr;
            capacity     = other.capacity;
            currentIndex = other.currentIndex;
            arr          = new Item[capacity];
            for (int i = 0; i < currentIndex; ++i) {
                arr[i] = other.arr[i];
            }
        }
        return *this;
    }

    void addToIndex(int index, Item value) {
        if (index < 0 || index > currentIndex) {
            throw std::out_of_range("Index out of range");
        }
        if (currentIndex >= capacity) {
            resize(capacity * 2);
        }
        for (int i = currentIndex; i > index; --i) {
            arr[i] = arr[i - 1];
        }
        arr[index] = value;
        ++currentIndex;
    }

    void addToEnd(Item value) {
        if (currentIndex >= capacity) {
            resize(capacity * 2);
        }
        arr[currentIndex++] = value;
    }

    void deleteAtIndex(int index) {
        if (index < 0 || index >= currentIndex) {
            throw std::out_of_range("Index out of range");
        }
        for (int i = index; i < currentIndex - 1; ++i) {
            arr[i] = arr[i + 1];
        }
        --currentIndex;
    }

    void replace(int index, Item value) {
        if (index < 0 || index >= currentIndex) {
            throw std::out_of_range("Index out of range");
        }
        arr[index] = value;
    }

    Item get(int index) const {
        if (index < 0 || index >= currentIndex) {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }

    int size() const {
        return currentIndex;
    }

    int getCapacity() const {
        return capacity;
    }

    bool isEmpty() const {
        return currentIndex == 0;
    }

    void clear() {
        currentIndex = 0;
    }

    void print() const {
        for (int i = 0; i < currentIndex; ++i) {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;
    }

    // ----- Serialization (binary) -----
    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&currentIndex), sizeof(currentIndex));
        out.write(reinterpret_cast<const char*>(&capacity),     sizeof(capacity));
        out.write(reinterpret_cast<const char*>(arr), sizeof(Item) * currentIndex);
    }

    void deserializeBinary(std::ifstream& in) {
        delete[] arr;
        in.read(reinterpret_cast<char*>(&currentIndex), sizeof(currentIndex));
        in.read(reinterpret_cast<char*>(&capacity),     sizeof(capacity));
        arr = new Item[capacity];
        in.read(reinterpret_cast<char*>(arr), sizeof(Item) * currentIndex);
    }

    // ----- Serialization (text) -----
    void serializeText(std::ofstream& out) const {
        out << currentIndex << " " << capacity << "\n";
        for (int i = 0; i < currentIndex; ++i) {
            out << arr[i] << " ";
        }
        out << "\n";
    }

    void deserializeText(std::ifstream& in) {
        delete[] arr;
        in >> currentIndex >> capacity;
        arr = new Item[capacity];
        for (int i = 0; i < currentIndex; ++i) {
            in >> arr[i];
        }
    }
};

} // namespace DataStructures

#endif // ARRAY_H