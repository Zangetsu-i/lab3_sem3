#include <gtest/gtest.h>
#include "Stack.h"

using namespace DataStructures;

class StackTest : public ::testing::Test {
protected:
    Stack stack;
};

TEST_F(StackTest, InitialState) {
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(stack.size(), 0);
}

TEST_F(StackTest, PushPop) {
    stack.push(10);
    stack.push(20);
    stack.push(30);
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.peek(), 30);
    EXPECT_EQ(stack.pop(), 30);
    EXPECT_EQ(stack.pop(), 20);
    EXPECT_EQ(stack.pop(), 10);
    EXPECT_TRUE(stack.isEmpty());
}

TEST_F(StackTest, PopEmptyThrows) {
    EXPECT_THROW(stack.pop(), std::runtime_error);
    EXPECT_THROW(stack.peek(), std::runtime_error);
}

TEST_F(StackTest, Search) {
    stack.push(10);
    stack.push(20);
    stack.push(30);
    EXPECT_TRUE(stack.search(20));
    EXPECT_FALSE(stack.search(99));
}

TEST_F(StackTest, Clear) {
    stack.push(1);
    stack.push(2);
    stack.push(3);
    stack.clear();
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(stack.size(), 0);
}

TEST_F(StackTest, CopyConstructor) {
    stack.push(10);
    stack.push(20);
    stack.push(30);

    Stack s2(stack);
    EXPECT_EQ(s2.size(), 3);
    EXPECT_EQ(s2.pop(), 30);
    EXPECT_EQ(s2.pop(), 20);
    EXPECT_EQ(s2.pop(), 10);
}

TEST_F(StackTest, AssignmentOperator) {
    stack.push(10);
    stack.push(20);

    Stack s2;
    s2.push(99);
    s2 = stack;

    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s2.pop(), 20);
    EXPECT_EQ(s2.pop(), 10);
}

TEST_F(StackTest, BinarySerialization) {
    stack.push(10);
    stack.push(20);
    stack.push(30);

    std::ofstream out("test_stack.bin", std::ios::binary);
    stack.serializeBinary(out);
    out.close();

    Stack s2;
    std::ifstream in("test_stack.bin", std::ios::binary);
    s2.deserializeBinary(in);
    in.close();
    std::remove("test_stack.bin");

    EXPECT_EQ(s2.size(), 3);
    EXPECT_EQ(s2.pop(), 30);
    EXPECT_EQ(s2.pop(), 20);
    EXPECT_EQ(s2.pop(), 10);
}

TEST_F(StackTest, TextSerialization) {
    stack.push(10);
    stack.push(20);
    stack.push(30);

    std::ofstream out("test_stack.txt");
    stack.serializeText(out);
    out.close();

    Stack s2;
    std::ifstream in("test_stack.txt");
    s2.deserializeText(in);
    in.close();
    std::remove("test_stack.txt");

    EXPECT_EQ(s2.size(), 3);
    EXPECT_EQ(s2.pop(), 30);
    EXPECT_EQ(s2.pop(), 20);
    EXPECT_EQ(s2.pop(), 10);
}