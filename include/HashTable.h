#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "labhead.h"
#include <iostream>
#include <fstream>

namespace DataStructures {

class HashTable {
private:
    struct Node {
        Item  key;
        Item  value;
        Node* next;
        Node(Item k, Item v) : key(k), value(v), next(nullptr) {}
    };

    Node** table;
    int    capacity;
    int    tableSize;
    float  loadFactorThreshold;

    int hashFunction(Item key) const {
        if (capacity == 0) return 0;
        int h = key % capacity;
        if (h < 0) h += capacity;
        return h;
    }

    void clearTable() {
        for (int i = 0; i < capacity; ++i) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        tableSize = 0;
    }

    void rehash() {
        int   oldCapacity = capacity;
        Node** oldTable   = table;

        capacity *= 2;
        if (capacity < 1) capacity = 1;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) {
            table[i] = nullptr;
        }

        int oldSize = tableSize;
        tableSize   = 0;

        for (int i = 0; i < oldCapacity; ++i) {
            Node* current = oldTable[i];
            while (current != nullptr) {
                insert(current->key, current->value);
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] oldTable;
        // теперь tableSize снова == oldSize
    }

public:
    HashTable(int initialCapacity = 16, float threshold = 0.75f)
        : table(nullptr),
          capacity(initialCapacity),
          tableSize(0),
          loadFactorThreshold(threshold)
    {
        if (capacity <= 0) capacity = 16;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        clearTable();
        delete[] table;
    }

    // Copy constructor
    HashTable(const HashTable& other)
        : table(nullptr),
          capacity(other.capacity),
          tableSize(0),
          loadFactorThreshold(other.loadFactorThreshold)
    {
        table = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) {
            table[i] = nullptr;
        }
        for (int i = 0; i < other.capacity; ++i) {
            Node* current = other.table[i];
            while (current != nullptr) {
                insert(current->key, current->value);
                current = current->next;
            }
        }
    }

    // Assignment operator
    HashTable& operator=(const HashTable& other) {
        if (this != &other) {
            clearTable();
            delete[] table;

            capacity            = other.capacity;
            tableSize           = 0;
            loadFactorThreshold = other.loadFactorThreshold;

            table = new Node*[capacity];
            for (int i = 0; i < capacity; ++i) {
                table[i] = nullptr;
            }
            for (int i = 0; i < other.capacity; ++i) {
                Node* current = other.table[i];
                while (current != nullptr) {
                    insert(current->key, current->value);
                    current = current->next;
                }
            }
        }
        return *this;
    }

    void insert(Item key, Item value) {
        if (capacity == 0) return;

        if (static_cast<float>(tableSize) / capacity >= loadFactorThreshold) {
            rehash();
        }

        int index = hashFunction(key);
        Node* current = table[index];

        // обновление существующего ключа
        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }

        // вставка нового
        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index]  = newNode;
        ++tableSize;
    }

    bool get(Item key, Item& value) const {
        if (capacity == 0) return false;
        int index = hashFunction(key);
        Node* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                value = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool remove(Item key) {
        if (capacity == 0) return false;
        int   index = hashFunction(key);
        Node* current = table[index];
        Node* prev    = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                --tableSize;
                return true;
            }
            prev    = current;
            current = current->next;
        }
        return false;
    }

    bool contains(Item key) const {
        Item dummy = 0;
        return get(key, dummy);
    }

    int size() const {
        return tableSize;
    }

    int getCapacity() const {
        return capacity;
    }

    bool isEmpty() const {
        return tableSize == 0;
    }

    void clear() {
        clearTable();
    }

    float getLoadFactor() const {
        if (capacity == 0) return 0.0f;
        return static_cast<float>(tableSize) / capacity;
    }

    void print() const {
        for (int i = 0; i < capacity; ++i) {
            if (table[i] != nullptr) {
                std::cout << "Bucket " << i << ": ";
                Node* current = table[i];
                while (current != nullptr) {
                    std::cout << "[" << current->key << ":" << current->value << "] ";
                    current = current->next;
                }
                std::cout << std::endl;
            }
        }
    }

    // ----- Serialization -----
    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&tableSize), sizeof(tableSize));
        out.write(reinterpret_cast<const char*>(&capacity),  sizeof(capacity));
        out.write(reinterpret_cast<const char*>(&loadFactorThreshold),
                  sizeof(loadFactorThreshold));
        for (int i = 0; i < capacity; ++i) {
            Node* current = table[i];
            while (current != nullptr) {
                out.write(reinterpret_cast<const char*>(&current->key),   sizeof(Item));
                out.write(reinterpret_cast<const char*>(&current->value), sizeof(Item));
                current = current->next;
            }
        }
    }

    void deserializeBinary(std::ifstream& in) {
        clearTable();
        delete[] table;

        int  storedSize = 0;
        in.read(reinterpret_cast<char*>(&storedSize), sizeof(storedSize));
        in.read(reinterpret_cast<char*>(&capacity),   sizeof(capacity));
        in.read(reinterpret_cast<char*>(&loadFactorThreshold),
                sizeof(loadFactorThreshold));

        table = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) {
            table[i] = nullptr;
        }

        tableSize = 0;
        for (int i = 0; i < storedSize; ++i) {
            Item key, value;
            in.read(reinterpret_cast<char*>(&key),   sizeof(Item));
            in.read(reinterpret_cast<char*>(&value), sizeof(Item));
            insert(key, value);
        }
    }

    void serializeText(std::ofstream& out) const {
        out << tableSize << " " << capacity << " " << loadFactorThreshold << "\n";
        for (int i = 0; i < capacity; ++i) {
            Node* current = table[i];
            while (current != nullptr) {
                out << current->key << " " << current->value << "\n";
                current = current->next;
            }
        }
    }

    void deserializeText(std::ifstream& in) {
        clearTable();
        delete[] table;

        int   storedSize = 0;
        in >> storedSize >> capacity >> loadFactorThreshold;

        table = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) {
            table[i] = nullptr;
        }

        tableSize = 0;
        for (int i = 0; i < storedSize; ++i) {
            Item key, value;
            in >> key >> value;
            insert(key, value);
        }
    }
};

} // namespace DataStructures

#endif // HASHTABLE_H
