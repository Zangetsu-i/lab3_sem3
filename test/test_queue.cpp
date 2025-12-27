#include <gtest/gtest.h>
#include "Queue.h"

using namespace DataStructures;

class QueueTest : public ::testing::Test {
protected:
    Queue queue;
};

TEST_F(QueueTest, InitialState) {
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_EQ(queue.size(), 0);
}

TEST_F(QueueTest, EnqueueDequeue) {
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.peek(), 10);
    EXPECT_EQ(queue.dequeue(), 10);
    EXPECT_EQ(queue.dequeue(), 20);
    EXPECT_EQ(queue.dequeue(), 30);
    EXPECT_TRUE(queue.isEmpty());
}

TEST_F(QueueTest, DequeueEmptyThrows) {
    EXPECT_THROW(queue.dequeue(), std::runtime_error);
    EXPECT_THROW(queue.peek(),    std::runtime_error);
}

TEST_F(QueueTest, Search) {
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    EXPECT_TRUE(queue.search(20));
    EXPECT_FALSE(queue.search(99));
}

TEST_F(QueueTest, Clear) {
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    queue.clear();
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_EQ(queue.size(), 0);
}

TEST_F(QueueTest, CopyConstructor) {
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);

    Queue q2(queue);
    EXPECT_EQ(q2.size(), 3);
    EXPECT_EQ(q2.dequeue(), 10);
    EXPECT_EQ(q2.dequeue(), 20);
    EXPECT_EQ(q2.dequeue(), 30);
}

TEST_F(QueueTest, AssignmentOperator) {
    queue.enqueue(10);
    queue.enqueue(20);

    Queue q2;
    q2.enqueue(99);
    q2 = queue;

    EXPECT_EQ(q2.size(), 2);
    EXPECT_EQ(q2.dequeue(), 10);
    EXPECT_EQ(q2.dequeue(), 20);
}

TEST_F(QueueTest, BinarySerialization) {
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);

    std::ofstream out("test_queue.bin", std::ios::binary);
    queue.serializeBinary(out);
    out.close();

    Queue q2;
    std::ifstream in("test_queue.bin", std::ios::binary);
    q2.deserializeBinary(in);
    in.close();
    std::remove("test_queue.bin");

    EXPECT_EQ(q2.size(), 3);
    EXPECT_EQ(q2.dequeue(), 10);
    EXPECT_EQ(q2.dequeue(), 20);
    EXPECT_EQ(q2.dequeue(), 30);
}

TEST_F(QueueTest, TextSerialization) {
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);

    std::ofstream out("test_queue.txt");
    queue.serializeText(out);
    out.close();

    Queue q2;
    std::ifstream in("test_queue.txt");
    q2.deserializeText(in);
    in.close();
    std::remove("test_queue.txt");

    EXPECT_EQ(q2.size(), 3);
    EXPECT_EQ(q2.dequeue(), 10);
    EXPECT_EQ(q2.dequeue(), 20);
    EXPECT_EQ(q2.dequeue(), 30);
}