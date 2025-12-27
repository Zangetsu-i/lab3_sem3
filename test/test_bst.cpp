#include <gtest/gtest.h>
#include "BinarySearchTree.h"
#include <fstream>

using namespace DataStructures;

class BSTTest : public ::testing::Test {
protected:
    BinarySearchTree* bst;

    void SetUp() override {
        bst = new BinarySearchTree();
    }

    void TearDown() override {
        delete bst;
    }
};

TEST_F(BSTTest, InitialState) {
    EXPECT_TRUE(bst->isEmpty());
    EXPECT_EQ(bst->size(), 0);
}

TEST_F(BSTTest, InsertSingle) {
    bst->insert(50);
    
    EXPECT_EQ(bst->size(), 1);
    EXPECT_FALSE(bst->isEmpty());
    EXPECT_TRUE(bst->search(50));
}

TEST_F(BSTTest, InsertMultiple) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->insert(20);
    bst->insert(40);
    
    EXPECT_EQ(bst->size(), 5);
    EXPECT_TRUE(bst->search(30));
    EXPECT_TRUE(bst->search(70));
}

TEST_F(BSTTest, InsertDuplicate) {
    bst->insert(50);
    bst->insert(50);
    
    EXPECT_EQ(bst->size(), 1); // Duplicates should not be inserted
}

TEST_F(BSTTest, Search) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    
    EXPECT_TRUE(bst->search(50));
    EXPECT_TRUE(bst->search(30));
    EXPECT_TRUE(bst->search(70));
    EXPECT_FALSE(bst->search(100));
}

TEST_F(BSTTest, SearchEmpty) {
    EXPECT_FALSE(bst->search(50));
}

TEST_F(BSTTest, RemoveLeaf) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->remove(30);
    
    EXPECT_EQ(bst->size(), 2);
    EXPECT_FALSE(bst->search(30));
    EXPECT_TRUE(bst->search(50));
    EXPECT_TRUE(bst->search(70));
}

TEST_F(BSTTest, RemoveNodeWithOneChild) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->insert(20);
    bst->remove(30);
    
    EXPECT_EQ(bst->size(), 3);
    EXPECT_FALSE(bst->search(30));
    EXPECT_TRUE(bst->search(20));
}

TEST_F(BSTTest, RemoveNodeWithTwoChildren) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->insert(20);
    bst->insert(40);
    bst->insert(60);
    bst->insert(80);
    
    bst->remove(50); // Root with two children
    
    EXPECT_EQ(bst->size(), 6);
    EXPECT_FALSE(bst->search(50));
    EXPECT_TRUE(bst->search(30));
    EXPECT_TRUE(bst->search(70));
}

TEST_F(BSTTest, RemoveRoot) {
    bst->insert(50);
    bst->remove(50);
    
    EXPECT_TRUE(bst->isEmpty());
}

TEST_F(BSTTest, RemoveNonExistent) {
    bst->insert(50);
    bst->insert(30);
    
    int sizeBefore = bst->size();
    bst->remove(100);
    
    EXPECT_EQ(bst->size(), sizeBefore); // Size should not change
}

TEST_F(BSTTest, Clear) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->clear();
    
    EXPECT_TRUE(bst->isEmpty());
    EXPECT_EQ(bst->size(), 0);
}

TEST_F(BSTTest, InsertAfterClear) {
    bst->insert(50);
    bst->clear();
    bst->insert(30);
    
    EXPECT_EQ(bst->size(), 1);
    EXPECT_TRUE(bst->search(30));
}

TEST_F(BSTTest, BalancedTree) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->insert(20);
    bst->insert(40);
    bst->insert(60);
    bst->insert(80);
    
    EXPECT_EQ(bst->size(), 7);
    for (int val : {20, 30, 40, 50, 60, 70, 80}) {
        EXPECT_TRUE(bst->search(val));
    }
}

TEST_F(BSTTest, UnbalancedTree) {
    // Create degenerate tree (like linked list)
    for (int i = 1; i <= 10; i++) {
        bst->insert(i);
    }
    
    EXPECT_EQ(bst->size(), 10);
    EXPECT_TRUE(bst->search(5));
    EXPECT_TRUE(bst->search(10));
}

TEST_F(BSTTest, CopyConstructor) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    
    BinarySearchTree bst2(*bst);
    
    EXPECT_EQ(bst2.size(), 3);
    EXPECT_TRUE(bst2.search(50));
    EXPECT_TRUE(bst2.search(30));
    EXPECT_TRUE(bst2.search(70));
}

TEST_F(BSTTest, AssignmentOperator) {
    bst->insert(50);
    bst->insert(30);
    
    BinarySearchTree bst2;
    bst2.insert(99);
    bst2 = *bst;
    
    EXPECT_EQ(bst2.size(), 2);
    EXPECT_TRUE(bst2.search(50));
    EXPECT_TRUE(bst2.search(30));
    EXPECT_FALSE(bst2.search(99));
}

TEST_F(BSTTest, IndependenceAfterCopy) {
    bst->insert(50);
    BinarySearchTree bst2(*bst);
    
    bst->insert(30);
    
    EXPECT_EQ(bst->size(), 2);
    EXPECT_EQ(bst2.size(), 1);
}

TEST_F(BSTTest, BinarySerialization) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    bst->insert(20);
    bst->insert(40);
    
    std::ofstream outFile("test_bst.bin", std::ios::binary);
    bst->serializeBinary(outFile);
    outFile.close();
    
    BinarySearchTree bst2;
    std::ifstream inFile("test_bst.bin", std::ios::binary);
    bst2.deserializeBinary(inFile);
    inFile.close();
    
    EXPECT_EQ(bst2.size(), 5);
    EXPECT_TRUE(bst2.search(50));
    EXPECT_TRUE(bst2.search(30));
    EXPECT_TRUE(bst2.search(70));
    EXPECT_TRUE(bst2.search(20));
    EXPECT_TRUE(bst2.search(40));
    
    std::remove("test_bst.bin");
}

TEST_F(BSTTest, TextSerialization) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    
    std::ofstream outFile("test_bst.txt");
    bst->serializeText(outFile);
    outFile.close();
    
    BinarySearchTree bst2;
    std::ifstream inFile("test_bst.txt");
    bst2.deserializeText(inFile);
    inFile.close();
    
    EXPECT_EQ(bst2.size(), 3);
    EXPECT_TRUE(bst2.search(50));
    EXPECT_TRUE(bst2.search(30));
    EXPECT_TRUE(bst2.search(70));
    
    std::remove("test_bst.txt");
}

TEST_F(BSTTest, LargeDataset) {
    for (int i = 0; i < 1000; i++) {
        bst->insert(i);
    }
    
    EXPECT_EQ(bst->size(), 1000);
    EXPECT_TRUE(bst->search(500));
    EXPECT_TRUE(bst->search(999));
    EXPECT_FALSE(bst->search(1000));
}

TEST_F(BSTTest, NegativeNumbers) {
    bst->insert(0);
    bst->insert(-10);
    bst->insert(10);
    bst->insert(-5);
    bst->insert(5);
    
    EXPECT_EQ(bst->size(), 5);
    EXPECT_TRUE(bst->search(-10));
    EXPECT_TRUE(bst->search(-5));
}

TEST_F(BSTTest, RemoveAll) {
    bst->insert(50);
    bst->insert(30);
    bst->insert(70);
    
    bst->remove(50);
    bst->remove(30);
    bst->remove(70);
    
    EXPECT_TRUE(bst->isEmpty());
}

// Benchmarks
TEST(BSTBenchmark, InsertPerformance) {
    BinarySearchTree bst;
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        bst.insert(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time to insert 10000 elements: " << duration.count() << " microseconds" << std::endl;
}

TEST(BSTBenchmark, SearchPerformance) {
    BinarySearchTree bst;
    for (int i = 0; i < 10000; i++) {
        bst.insert(i);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        bst.search(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time for 1000 searches: " << duration.count() << " microseconds" << std::endl;
}

TEST(BSTBenchmark, BalancedVsUnbalanced) {
    BinarySearchTree balanced, unbalanced;
    
    // Balanced: insert in mixed order
    std::vector<int> values = {50, 25, 75, 12, 37, 62, 87, 6, 18, 31, 43};
    for (int val : values) {
        balanced.insert(val);
    }
    
    // Unbalanced: insert in order
    for (int i = 1; i <= 11; i++) {
        unbalanced.insert(i);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        balanced.search(37);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto balancedTime = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        unbalanced.search(7);
    }
    end = std::chrono::high_resolution_clock::now();
    auto unbalancedTime = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    
    std::cout << "Balanced tree search time: " << balancedTime.count() << " ns" << std::endl;
    std::cout << "Unbalanced tree search time: " << unbalancedTime.count() << " ns" << std::endl;
}