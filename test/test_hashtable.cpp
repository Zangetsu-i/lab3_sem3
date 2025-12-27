#include <gtest/gtest.h>
#include "HashTable.h"
#include <fstream>
#include <chrono>

using namespace DataStructures;

class HashTableTest : public ::testing::Test {
protected:
    HashTable* ht;

    void SetUp() override {
        ht = new HashTable(8);
    }

    void TearDown() override {
        delete ht;
    }
};

TEST_F(HashTableTest, InitialState) {
    EXPECT_EQ(ht->size(), 0);
    EXPECT_TRUE(ht->isEmpty());
    EXPECT_EQ(ht->getCapacity(), 8);
}

TEST_F(HashTableTest, InsertAndGet) {
    ht->insert(1, 100);
    ht->insert(2, 200);
    ht->insert(3, 300);

    Item value;
    EXPECT_TRUE(ht->get(1, value));
    EXPECT_EQ(value, 100);

    EXPECT_TRUE(ht->get(2, value));
    EXPECT_EQ(value, 200);

    EXPECT_TRUE(ht->get(3, value));
    EXPECT_EQ(value, 300);

    EXPECT_EQ(ht->size(), 3);
}

TEST_F(HashTableTest, UpdateValue) {
    ht->insert(1, 100);
    ht->insert(1, 150);

    Item value;
    EXPECT_TRUE(ht->get(1, value));
    EXPECT_EQ(value, 150);
    EXPECT_EQ(ht->size(), 1);
}

TEST_F(HashTableTest, GetNonExistent) {
    Item value;
    EXPECT_FALSE(ht->get(999, value));
}

TEST_F(HashTableTest, Remove) {
    ht->insert(1, 100);
    ht->insert(2, 200);

    EXPECT_TRUE(ht->remove(1));
    EXPECT_EQ(ht->size(), 1);

    Item value;
    EXPECT_FALSE(ht->get(1, value));
    EXPECT_TRUE(ht->get(2, value));
}

TEST_F(HashTableTest, RemoveNonExistent) {
    EXPECT_FALSE(ht->remove(999));
}

TEST_F(HashTableTest, Contains) {
    ht->insert(1, 100);
    
    EXPECT_TRUE(ht->contains(1));
    EXPECT_FALSE(ht->contains(999));
}

TEST_F(HashTableTest, Collision) {
    // Insert keys that will collide
    ht->insert(1, 100);
    ht->insert(9, 900);  // 9 % 8 = 1, collision with key 1

    Item value;
    EXPECT_TRUE(ht->get(1, value));
    EXPECT_EQ(value, 100);

    EXPECT_TRUE(ht->get(9, value));
    EXPECT_EQ(value, 900);
}

TEST_F(HashTableTest, AutomaticRehashing) {
    // Insert enough elements to trigger rehashing
    for (int i = 0; i < 10; i++) {
        ht->insert(i, i * 10);
    }

    EXPECT_GT(ht->getCapacity(), 8);
    
    // Verify all elements are still accessible
    for (int i = 0; i < 10; i++) {
        Item value;
        EXPECT_TRUE(ht->get(i, value));
        EXPECT_EQ(value, i * 10);
    }
}

TEST_F(HashTableTest, LoadFactor) {
    float initialLoadFactor = ht->getLoadFactor();
    EXPECT_FLOAT_EQ(initialLoadFactor, 0.0f);

    ht->insert(1, 100);
    ht->insert(2, 200);

    float loadFactor = ht->getLoadFactor();
    EXPECT_GT(loadFactor, 0.0f);
    EXPECT_LT(loadFactor, 1.0f);
}

TEST_F(HashTableTest, Clear) {
    ht->insert(1, 100);
    ht->insert(2, 200);
    ht->clear();

    EXPECT_EQ(ht->size(), 0);
    EXPECT_TRUE(ht->isEmpty());
}

TEST_F(HashTableTest, CopyConstructor) {
    ht->insert(1, 100);
    ht->insert(2, 200);

    HashTable ht2(*ht);

    Item value;
    EXPECT_TRUE(ht2.get(1, value));
    EXPECT_EQ(value, 100);
    EXPECT_TRUE(ht2.get(2, value));
    EXPECT_EQ(value, 200);
    EXPECT_EQ(ht2.size(), 2);
}

TEST_F(HashTableTest, AssignmentOperator) {
    ht->insert(1, 100);
    ht->insert(2, 200);

    HashTable ht2;
    ht2 = *ht;

    Item value;
    EXPECT_TRUE(ht2.get(1, value));
    EXPECT_EQ(value, 100);
    EXPECT_TRUE(ht2.get(2, value));
    EXPECT_EQ(value, 200);
}

TEST_F(HashTableTest, BinarySerialization) {
    ht->insert(1, 100);
    ht->insert(2, 200);
    ht->insert(3, 300);

    std::ofstream outFile("test_hashtable.bin", std::ios::binary);
    ht->serializeBinary(outFile);
    outFile.close();

    HashTable ht2;
    std::ifstream inFile("test_hashtable.bin", std::ios::binary);
    ht2.deserializeBinary(inFile);
    inFile.close();

    EXPECT_EQ(ht2.size(), 3);
    
    Item value;
    EXPECT_TRUE(ht2.get(1, value));
    EXPECT_EQ(value, 100);
    EXPECT_TRUE(ht2.get(2, value));
    EXPECT_EQ(value, 200);
    EXPECT_TRUE(ht2.get(3, value));
    EXPECT_EQ(value, 300);

    std::remove("test_hashtable.bin");
}

TEST_F(HashTableTest, TextSerialization) {
    ht->insert(1, 100);
    ht->insert(2, 200);
    ht->insert(3, 300);

    std::ofstream outFile("test_hashtable.txt");
    ht->serializeText(outFile);
    outFile.close();

    HashTable ht2;
    std::ifstream inFile("test_hashtable.txt");
    ht2.deserializeText(inFile);
    inFile.close();

    EXPECT_EQ(ht2.size(), 3);
    
    Item value;
    EXPECT_TRUE(ht2.get(1, value));
    EXPECT_EQ(value, 100);
    EXPECT_TRUE(ht2.get(2, value));
    EXPECT_EQ(value, 200);
    EXPECT_TRUE(ht2.get(3, value));
    EXPECT_EQ(value, 300);

    std::remove("test_hashtable.txt");
}

TEST_F(HashTableTest, LargeDataset) {
    for (int i = 0; i < 1000; i++) {
        ht->insert(i, i * 10);
    }

    EXPECT_EQ(ht->size(), 1000);

    // Verify random access
    Item value;
    EXPECT_TRUE(ht->get(500, value));
    EXPECT_EQ(value, 5000);
    EXPECT_TRUE(ht->get(999, value));
    EXPECT_EQ(value, 9990);
}

// Benchmarks
TEST(HashTableBenchmark, InsertPerformance) {
    HashTable ht(100);
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        ht.insert(i, i * 10);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time to insert 10000 elements: " << duration.count() << " microseconds" << std::endl;
}

TEST(HashTableBenchmark, LookupPerformance) {
    HashTable ht(1000);
    for (int i = 0; i < 10000; i++) {
        ht.insert(i, i * 10);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        Item value;
        ht.get(i, value);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time for 10000 lookups: " << duration.count() << " microseconds" << std::endl;
}

TEST(HashTableBenchmark, CollisionHandling) {
    HashTable ht(10); // Small capacity to force collisions
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        ht.insert(i, i * 10);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Time to insert 1000 elements with collisions: " << duration.count() << " microseconds" << std::endl;
    std::cout << "Final capacity: " << ht.getCapacity() << std::endl;
    std::cout << "Load factor: " << ht.getLoadFactor() << std::endl;
}