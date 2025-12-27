#include <gtest/gtest.h>
#include "ForwardList.h"
#include <fstream>

using namespace DataStructures;

class ForwardListTest : public ::testing::Test {
protected:
    ForwardList* list;

    void SetUp() override {
        list = new ForwardList();
    }

    void TearDown() override {
        delete list;
    }
};

TEST_F(ForwardListTest, InitialState) {
    EXPECT_TRUE(list->isEmpty());
    EXPECT_EQ(list->size(), 0);
}

TEST_F(ForwardListTest, AddFront) {
    list->addFront(10);
    list->addFront(20);
    list->addFront(30);
    
    EXPECT_EQ(list->size(), 3);
    EXPECT_FALSE(list->isEmpty());
}

TEST_F(ForwardListTest, AddBack) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    
    EXPECT_EQ(list->size(), 3);
}

TEST_F(ForwardListTest, AddBefore) {
    list->addBack(10);
    list->addBack(30);
    list->addBefore(30, 20);
    
    EXPECT_EQ(list->size(), 3);
    EXPECT_TRUE(list->search(20));
}

TEST_F(ForwardListTest, AddBeforeFirst) {
    list->addBack(10);
    list->addBefore(10, 5);
    
    EXPECT_EQ(list->size(), 2);
    EXPECT_TRUE(list->search(5));
}

TEST_F(ForwardListTest, AddAfter) {
    list->addBack(10);
    list->addBack(30);
    list->addAfter(10, 20);
    
    EXPECT_EQ(list->size(), 3);
    EXPECT_TRUE(list->search(20));
}

TEST_F(ForwardListTest, DeleteFront) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    list->deleteFront();
    
    EXPECT_EQ(list->size(), 2);
    EXPECT_FALSE(list->search(10));
}

TEST_F(ForwardListTest, DeleteBack) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    list->deleteBack();
    
    EXPECT_EQ(list->size(), 2);
    EXPECT_FALSE(list->search(30));
}

TEST_F(ForwardListTest, DeleteValue) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    list->deleteValue(20);
    
    EXPECT_EQ(list->size(), 2);
    EXPECT_FALSE(list->search(20));
    EXPECT_TRUE(list->search(10));
    EXPECT_TRUE(list->search(30));
}

TEST_F(ForwardListTest, DeleteValueFirst) {
    list->addBack(10);
    list->addBack(20);
    list->deleteValue(10);
    
    EXPECT_EQ(list->size(), 1);
    EXPECT_FALSE(list->search(10));
}

TEST_F(ForwardListTest, DeleteFromEmpty) {
    EXPECT_THROW(list->deleteFront(), std::runtime_error);
    EXPECT_THROW(list->deleteBack(), std::runtime_error);
}

TEST_F(ForwardListTest, Search) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    
    EXPECT_TRUE(list->search(20));
    EXPECT_FALSE(list->search(99));
}

TEST_F(ForwardListTest, SearchEmpty) {
    EXPECT_FALSE(list->search(10));
}

TEST_F(ForwardListTest, Clear) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    list->clear();
    
    EXPECT_TRUE(list->isEmpty());
    EXPECT_EQ(list->size(), 0);
}

TEST_F(ForwardListTest, CopyConstructor) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    
    ForwardList list2(*list);
    
    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
}

TEST_F(ForwardListTest, AssignmentOperator) {
    list->addBack(10);
    list->addBack(20);
    
    ForwardList list2;
    list2.addBack(99);
    list2 = *list;
    
    EXPECT_EQ(list2.size(), 2);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_FALSE(list2.search(99));
}

TEST_F(ForwardListTest, BinarySerialization) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    
    std::ofstream outFile("test_flist.bin", std::ios::binary);
    list->serializeBinary(outFile);
    outFile.close();
    
    ForwardList list2;
    std::ifstream inFile("test_flist.bin", std::ios::binary);
    list2.deserializeBinary(inFile);
    inFile.close();
    
    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
    
    std::remove("test_flist.bin");
}

TEST_F(ForwardListTest, TextSerialization) {
    list->addBack(10);
    list->addBack(20);
    list->addBack(30);
    
    std::ofstream outFile("test_flist.txt");
    list->serializeText(outFile);
    outFile.close();
    
    ForwardList list2;
    std::ifstream inFile("test_flist.txt");
    list2.deserializeText(inFile);
    inFile.close();
    
    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
    
    std::remove("test_flist.txt");
}

TEST_F(ForwardListTest, LargeDataset) {
    for (int i = 0; i < 1000; i++) {
        list->addBack(i);
    }
    
    EXPECT_EQ(list->size(), 1000);
    EXPECT_TRUE(list->search(500));
    EXPECT_TRUE(list->search(999));
}

// Benchmarks
TEST(ForwardListBenchmark, AddFrontPerformance) {
    ForwardList list;
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        list.addFront(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time to add 10000 elements to front: " << duration.count() << " microseconds" << std::endl;
}

TEST(ForwardListBenchmark, SearchPerformance) {
    ForwardList list;
    for (int i = 0; i < 10000; i++) {
        list.addBack(i);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        list.search(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time for 1000 searches: " << duration.count() << " microseconds" << std::endl;
}