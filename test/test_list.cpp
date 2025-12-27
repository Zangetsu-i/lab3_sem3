#include <gtest/gtest.h>
#include "List.h"

using namespace DataStructures;

class DoublyListTest : public ::testing::Test {
protected:
    DoublyLinkedList list;

    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(DoublyListTest, InitialState) {
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.size(), 0);
}

TEST_F(DoublyListTest, AddFrontAndBack) {
    list.addFront(20);
    list.addFront(10);
    list.addBack(30);
    EXPECT_EQ(list.size(), 3);
    EXPECT_TRUE(list.search(10));
    EXPECT_TRUE(list.search(20));
    EXPECT_TRUE(list.search(30));
}

TEST_F(DoublyListTest, AddBeforeAndAfterMiddle) {
    list.addBack(10);
    list.addBack(30);
    list.addBefore(30, 20); // 10,20,30
    list.addAfter(20, 25);  // 10,20,25,30
    EXPECT_EQ(list.size(), 4);
    EXPECT_TRUE(list.search(25));
}

TEST_F(DoublyListTest, DeleteFrontBackValue) {
    list.addBack(10);
    list.addBack(20);
    list.addBack(30);
    list.deleteFront();      // 20,30
    EXPECT_FALSE(list.search(10));
    EXPECT_EQ(list.size(), 2);

    list.deleteBack();       // 20
    EXPECT_FALSE(list.search(30));
    EXPECT_EQ(list.size(), 1);

    list.deleteValue(20);    // empty
    EXPECT_TRUE(list.isEmpty());
}

TEST_F(DoublyListTest, DeleteFromEmptyThrows) {
    EXPECT_THROW(list.deleteFront(), std::runtime_error);
    EXPECT_THROW(list.deleteBack(),  std::runtime_error);
    EXPECT_THROW(list.deleteValue(1), std::runtime_error);
}

TEST_F(DoublyListTest, Clear) {
    list.addBack(1);
    list.addBack(2);
    list.addBack(3);
    list.clear();
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.size(), 0);
}

TEST_F(DoublyListTest, CopyConstructor) {
    list.addBack(10);
    list.addBack(20);
    list.addBack(30);

    DoublyLinkedList list2(list);
    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
}

TEST_F(DoublyListTest, AssignmentOperator) {
    list.addBack(10);
    list.addBack(20);

    DoublyLinkedList list2;
    list2.addBack(99);
    list2 = list;

    EXPECT_EQ(list2.size(), 2);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_FALSE(list2.search(99));
}

TEST_F(DoublyListTest, BinarySerialization) {
    list.addBack(10);
    list.addBack(20);
    list.addBack(30);

    std::ofstream out("test_dlist.bin", std::ios::binary);
    list.serializeBinary(out);
    out.close();

    DoublyLinkedList list2;
    std::ifstream in("test_dlist.bin", std::ios::binary);
    list2.deserializeBinary(in);
    in.close();
    std::remove("test_dlist.bin");

    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
}

TEST_F(DoublyListTest, TextSerialization) {
    list.addBack(10);
    list.addBack(20);
    list.addBack(30);

    std::ofstream out("test_dlist.txt");
    list.serializeText(out);
    out.close();

    DoublyLinkedList list2;
    std::ifstream in("test_dlist.txt");
    list2.deserializeText(in);
    in.close();
    std::remove("test_dlist.txt");

    EXPECT_EQ(list2.size(), 3);
    EXPECT_TRUE(list2.search(10));
    EXPECT_TRUE(list2.search(20));
    EXPECT_TRUE(list2.search(30));
}