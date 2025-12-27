#include <gtest/gtest.h>
#include "Array.h"
#include <fstream>

using namespace DataStructures;

class ArrayTest : public ::testing::Test {
protected:
    Array* arr;

    void SetUp() override {
        arr = new Array(5);
    }

    void TearDown() override {
        delete arr;
    }
};

TEST_F(ArrayTest, InitialState) {
    EXPECT_EQ(arr->size(), 0);
    EXPECT_EQ(arr->getCapacity(), 5);
    EXPECT_TRUE(arr->isEmpty());
}

TEST_F(ArrayTest, AddToEnd) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->addToEnd(30);
    
    EXPECT_EQ(arr->size(), 3);
    EXPECT_EQ(arr->get(0), 10);
    EXPECT_EQ(arr->get(1), 20);
    EXPECT_EQ(arr->get(2), 30);
    EXPECT_FALSE(arr->isEmpty());
}

TEST_F(ArrayTest, AddToIndex) {
    arr->addToEnd(10);
    arr->addToEnd(30);
    arr->addToIndex(1, 20);
    
    EXPECT_EQ(arr->size(), 3);
    EXPECT_EQ(arr->get(0), 10);
    EXPECT_EQ(arr->get(1), 20);
    EXPECT_EQ(arr->get(2), 30);
}

TEST_F(ArrayTest, AutomaticResize) {
    for (int i = 0; i < 10; i++) {
        arr->addToEnd(i);
    }
    
    EXPECT_EQ(arr->size(), 10);
    EXPECT_GE(arr->getCapacity(), 10);
}

TEST_F(ArrayTest, DeleteAtIndex) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->addToEnd(30);
    arr->deleteAtIndex(1);
    
    EXPECT_EQ(arr->size(), 2);
    EXPECT_EQ(arr->get(0), 10);
    EXPECT_EQ(arr->get(1), 30);
}

TEST_F(ArrayTest, Replace) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->replace(1, 25);
    
    EXPECT_EQ(arr->get(1), 25);
}

TEST_F(ArrayTest, GetOutOfRange) {
    arr->addToEnd(10);
    EXPECT_THROW(arr->get(5), std::out_of_range);
}

TEST_F(ArrayTest, DeleteOutOfRange) {
    EXPECT_THROW(arr->deleteAtIndex(0), std::out_of_range);
}

TEST_F(ArrayTest, Clear) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->clear();
    
    EXPECT_EQ(arr->size(), 0);
    EXPECT_TRUE(arr->isEmpty());
}

TEST_F(ArrayTest, CopyConstructor) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    
    Array arr2(*arr);
    EXPECT_EQ(arr2.size(), 2);
    EXPECT_EQ(arr2.get(0), 10);
    EXPECT_EQ(arr2.get(1), 20);
}

TEST_F(ArrayTest, AssignmentOperator) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    
    Array arr2;
    arr2 = *arr;
    
    EXPECT_EQ(arr2.size(), 2);
    EXPECT_EQ(arr2.get(0), 10);
    EXPECT_EQ(arr2.get(1), 20);
}

TEST_F(ArrayTest, BinarySerialization) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->addToEnd(30);
    
    std::ofstream outFile("test_array.bin", std::ios::binary);
    arr->serializeBinary(outFile);
    outFile.close();
    
    Array arr2;
    std::ifstream inFile("test_array.bin", std::ios::binary);
    arr2.deserializeBinary(inFile);
    inFile.close();
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2.get(0), 10);
    EXPECT_EQ(arr2.get(1), 20);
    EXPECT_EQ(arr2.get(2), 30);
    
    std::remove("test_array.bin");
}

TEST_F(ArrayTest, TextSerialization) {
    arr->addToEnd(10);
    arr->addToEnd(20);
    arr->addToEnd(30);
    
    std::ofstream outFile("test_array.txt");
    arr->serializeText(outFile);
    outFile.close();
    
    Array arr2;
    std::ifstream inFile("test_array.txt");
    arr2.deserializeText(inFile);
    inFile.close();
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2.get(0), 10);
    EXPECT_EQ(arr2.get(1), 20);
    EXPECT_EQ(arr2.get(2), 30);
    
    std::remove("test_array.txt");
}

// Benchmarks
TEST(ArrayBenchmark, AddToEndPerformance) {
    Array arr(1000);
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        arr.addToEnd(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time to add 10000 elements: " << duration.count() << " microseconds" << std::endl;
    EXPECT_LT(duration.count(), 10000); // Should be less than 10ms
}

TEST(ArrayBenchmark, RandomAccessPerformance) {
    Array arr;
    for (int i = 0; i < 10000; i++) {
        arr.addToEnd(i);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        volatile int val = arr.get(i % 10000);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time for 10000 random accesses: " << duration.count() << " microseconds" << std::endl;
    EXPECT_LT(duration.count(), 5000); // Should be very fast
}