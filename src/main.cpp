#include <iostream>
#include <fstream>
#include <chrono>

#include "Array.h"
#include "ForwardList.h"
#include "Stack.h"
#include "Queue.h"
#include "BinarySearchTree.h"
#include "HashTable.h"

using namespace DataStructures;
using namespace std;
using namespace std::chrono;

void demonstrateArray() {
    cout << "\n=== Демонстрация массива ===" << endl;
    Array arr(5);
    arr.addToEnd(10);
    arr.addToEnd(20);
    arr.addToEnd(30);
    arr.addToIndex(1, 15);
    cout << "Массив после вставок: ";
    arr.print();

    // --- бинарная сериализация ---
    ofstream bout("array_data.bin", ios::binary);
    arr.serializeBinary(bout);
    bout.close();

    Array arrBin;
    ifstream bin("array_data.bin", ios::binary);
    arrBin.deserializeBinary(bin);
    bin.close();
    cout << "Массив после бинарной десериализации: ";
    arrBin.print();

    // --- текстовая сериализация ---
    ofstream tout("array_data.txt");
    arr.serializeText(tout);
    tout.close();

    Array arrTxt;
    ifstream tin("array_data.txt");
    arrTxt.deserializeText(tin);
    tin.close();
    cout << "Массив после текстовой десериализации: ";
    arrTxt.print();
}

void demonstrateForwardList() {
    cout << "\n=== Демонстрация односвязного списка ===" << endl;
    ForwardList list;
    list.addFront(10);
    list.addBack(20);
    list.addBack(30);
    list.addAfter(20, 25);
    cout << "Список: ";
    list.print();

    // бинарный формат
    ofstream bout("flist_data.bin", ios::binary);
    list.serializeBinary(bout);
    bout.close();

    ForwardList listBin;
    ifstream bin("flist_data.bin", ios::binary);
    listBin.deserializeBinary(bin);
    bin.close();
    cout << "Список после бинарной десериализации: ";
    listBin.print();

    // текстовый формат
    ofstream tout("flist_data.txt");
    list.serializeText(tout);
    tout.close();

    ForwardList listTxt;
    ifstream tin("flist_data.txt");
    listTxt.deserializeText(tin);
    tin.close();
    cout << "Список после текстовой десериализации: ";
    listTxt.print();
}

void demonstrateStack() {
    cout << "\n=== Демонстрация стека ===" << endl;
    Stack stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    cout << "Стек: ";
    stack.print();

    ofstream bout("stack_data.bin", ios::binary);
    stack.serializeBinary(bout);
    bout.close();

    Stack sBin;
    ifstream bin("stack_data.bin", ios::binary);
    sBin.deserializeBinary(bin);
    bin.close();
    cout << "Стек после бинарной десериализации: ";
    sBin.print();

    ofstream tout("stack_data.txt");
    stack.serializeText(tout);
    tout.close();

    Stack sTxt;
    ifstream tin("stack_data.txt");
    sTxt.deserializeText(tin);
    tin.close();
    cout << "Стек после текстовой десериализации: ";
    sTxt.print();
}

void demonstrateQueue() {
    cout << "\n=== Демонстрация очереди ===" << endl;
    Queue queue;
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    cout << "Очередь: ";
    queue.print();

    ofstream bout("queue_data.bin", ios::binary);
    queue.serializeBinary(bout);
    bout.close();

    Queue qBin;
    ifstream bin("queue_data.bin", ios::binary);
    qBin.deserializeBinary(bin);
    bin.close();
    cout << "Очередь после бинарной десериализации: ";
    qBin.print();

    ofstream tout("queue_data.txt");
    queue.serializeText(tout);
    tout.close();

    Queue qTxt;
    ifstream tin("queue_data.txt");
    qTxt.deserializeText(tin);
    tin.close();
    cout << "Очередь после текстовой десериализации: ";
    qTxt.print();
}

void demonstrateBST() {
    cout << "\n=== Демонстрация двоичного дерева поиска ===" << endl;
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    bst.printInorder();
    bst.printPreorder();
    bst.printPostorder();

    cout << "Поиск 40: " << (bst.search(40) ? "найдено" : "не найдено") << endl;
    cout << "Поиск 100: " << (bst.search(100) ? "найдено" : "не найдено") << endl;

    bst.remove(30);
    cout << "После удаления 30 (обход inorder): ";
    bst.printInorder();
}

void demonstrateHashTable() {
    cout << "\n=== Демонстрация хеш-таблицы ===" << endl;
    HashTable ht(8);
    ht.insert(1, 100);
    ht.insert(2, 200);
    ht.insert(3, 300);
    ht.insert(9, 900); // коллизия с ключом 1

    cout << "Содержимое хеш-таблицы:" << endl;
    ht.print();

    Item value;
    if (ht.get(2, value)) {
        cout << "Значение для ключа 2: " << value << endl;
    }

    cout << "Размер: " << ht.size() << endl;
    cout << "Коэффициент заполнения: " << ht.getLoadFactor() << endl;

    ht.remove(2);
    cout << "\nПосле удаления ключа 2:" << endl;
    ht.print();
}

void performanceComparison() {
    cout << "\n=== Сравнение производительности ===" << endl;

    Array arr(1000);
    ForwardList list;

    auto start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        arr.addToEnd(i);
    }
    auto end = high_resolution_clock::now();
    auto arrayTime = duration_cast<microseconds>(end - start);

    start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        list.addBack(i);
    }
    end = high_resolution_clock::now();
    auto listTime = duration_cast<microseconds>(end - start);

    cout << "Время вставки (1000 элементов) в Array: " << arrayTime.count() << " мкс" << endl;
    cout << "Время вставки (1000 элементов) в ForwardList: " << listTime.count() << " мкс" << endl;

    HashTable ht(100);
    BinarySearchTree bst;
    for (int i = 0; i < 1000; i++) {
        ht.insert(i, i * 10);
        bst.insert(i);
    }

    start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        Item val;
        ht.get(i, val);
    }
    end = high_resolution_clock::now();
    auto htTime = duration_cast<microseconds>(end - start);

    start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        bst.search(i);
    }
    end = high_resolution_clock::now();
    auto bstTime = duration_cast<microseconds>(end - start);

    cout << "Время поиска в HashTable (1000 запросов): " << htTime.count() << " мкс" << endl;
    cout << "Время поиска в BST (1000 запросов): " << bstTime.count() << " мкс" << endl;
}

int main() {
    cout << "==================================================\n";
    cout << " Демонстрация библиотеки структур данных\n";
    cout << "==================================================\n";

    try {
        demonstrateArray();
        demonstrateForwardList();
        demonstrateStack();
        demonstrateQueue();
        demonstrateBST();
        demonstrateHashTable();
        performanceComparison();

        cout << "\n==================================================\n";
        cout << " Все демонстрации успешно выполнены!\n";
        cout << "==================================================\n";
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
