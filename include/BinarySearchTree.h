#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include "labhead.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

namespace DataStructures {

class BinarySearchTree {
private:
    struct Node {
        Item  data;
        Node* left;
        Node* right;
        explicit Node(Item d) : data(d), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int   treeSize;

    Node* copyTree(Node* node) {
        if (node == nullptr) return nullptr;
        Node* newNode = new Node(node->data);
        newNode->left  = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }

    void clearTree(Node* node) {
        if (node == nullptr) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

    Node* insertNode(Node* node, Item value) {
        if (node == nullptr) {
            ++treeSize;
            return new Node(value);
        }
        if (value < node->data) {
            node->left = insertNode(node->left, value);
        } else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }
        // дубликаты игнорируются
        return node;
    }

    Node* findMin(Node* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* deleteNode(Node* node, Item value) {
        if (node == nullptr) return nullptr;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        } else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        } else {
            // узел найден
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                --treeSize;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                --treeSize;
                return temp;
            } else {
                // два потомка
                Node* temp = findMin(node->right);
                node->data = temp->data;
                node->right = deleteNode(node->right, temp->data);
                // treeSize уже уменьшен в рекурсивном вызове, ничего не добавляем
            }
        }
        return node;
    }

    bool searchNode(Node* node, Item value) const {
        if (node == nullptr) return false;
        if (value == node->data) return true;
        if (value < node->data)  return searchNode(node->left, value);
        return searchNode(node->right, value);
    }

    void inorderTraversal(Node* node) const {
        if (node == nullptr) return;
        inorderTraversal(node->left);
        std::cout << node->data << " ";
        inorderTraversal(node->right);
    }

    void preorderTraversal(Node* node) const {
        if (node == nullptr) return;
        std::cout << node->data << " ";
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }

    void postorderTraversal(Node* node) const {
        if (node == nullptr) return;
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        std::cout << node->data << " ";
    }

    void serializePreorder(Node* node, std::ofstream& out) const {
        if (node == nullptr) {
            out << "N ";
            return;
        }
        out << node->data << " ";
        serializePreorder(node->left, out);
        serializePreorder(node->right, out);
    }

    void serializePreorderToStream(Node* node, std::ostringstream& oss) const {
        if (node == nullptr) {
            oss << "N ";
            return;
        }
        oss << node->data << " ";
        serializePreorderToStream(node->left, oss);
        serializePreorderToStream(node->right, oss);
    }

    Node* deserializePreorder(std::istringstream& iss) {
        std::string token;
        if (!(iss >> token) || token == "N") {
            return nullptr;
        }
        Item value = static_cast<Item>(std::stoi(token));
        Node* node = new Node(value);
        node->left  = deserializePreorder(iss);
        node->right = deserializePreorder(iss);
        ++treeSize;
        return node;
    }

public:
    BinarySearchTree() : root(nullptr), treeSize(0) {}

    ~BinarySearchTree() {
        clear();
    }

    // Copy constructor
    BinarySearchTree(const BinarySearchTree& other)
        : root(nullptr), treeSize(0)
    {
        root     = copyTree(other.root);
        treeSize = other.treeSize;
    }

    // Assignment operator
    BinarySearchTree& operator=(const BinarySearchTree& other) {
        if (this != &other) {
            clear();
            root     = copyTree(other.root);
            treeSize = other.treeSize;
        }
        return *this;
    }

    void insert(Item value) {
        root = insertNode(root, value);
    }

    void remove(Item value) {
        root = deleteNode(root, value);
    }

    bool search(Item value) const {
        return searchNode(root, value);
    }

    int size() const {
        return treeSize;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    void clear() {
        clearTree(root);
        root = nullptr;
        treeSize = 0;
    }

    void printInorder() const {
        std::cout << "Inorder: ";
        inorderTraversal(root);
        std::cout << std::endl;
    }

    void printPreorder() const {
        std::cout << "Preorder: ";
        preorderTraversal(root);
        std::cout << std::endl;
    }

    void printPostorder() const {
        std::cout << "Postorder: ";
        postorderTraversal(root);
        std::cout << std::endl;
    }

    // ----- Serialization -----
    void serializeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&treeSize), sizeof(treeSize));
        std::ostringstream oss;
        serializePreorderToStream(root, oss);
        std::string data    = oss.str();
        int         dataLen = static_cast<int>(data.size());
        out.write(reinterpret_cast<const char*>(&dataLen), sizeof(dataLen));
        out.write(data.c_str(), dataLen);
    }

    void deserializeBinary(std::ifstream& in) {
        clear();
        int sizeFromFile = 0;
        in.read(reinterpret_cast<char*>(&sizeFromFile), sizeof(sizeFromFile));
        int dataLen = 0;
        in.read(reinterpret_cast<char*>(&dataLen), sizeof(dataLen));
        char* buffer = new char[dataLen + 1];
        in.read(buffer, dataLen);
        buffer[dataLen] = '\0';
        std::istringstream iss(buffer);
        delete[] buffer;
        treeSize = 0;
        root = deserializePreorder(iss);
    }

    void serializeText(std::ofstream& out) const {
        out << treeSize << "\n";
        serializePreorder(root, out);
        out << "\n";
    }

    void deserializeText(std::ifstream& in) {
        clear();
        int sizeFromFile = 0;
        in >> sizeFromFile;
        std::string line;
        std::getline(in, line); // skip end of line
        std::getline(in, line);
        std::istringstream iss(line);
        treeSize = 0;
        root = deserializePreorder(iss);
    }
};

} // namespace DataStructures

#endif // BINARYSEARCHTREE_H