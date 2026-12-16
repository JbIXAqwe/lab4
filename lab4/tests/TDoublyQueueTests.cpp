#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "TDoublyQueue.h"

TEST(TDoublyQueueTest, BasicOperations) {
    TDoublyQueue<int> deque;
    EXPECT_TRUE(deque.IsEmpty());
    EXPECT_EQ(deque.Size(), 0);

    deque.PushBack(10);
    deque.PushBack(20);
    deque.PushFront(5);

    EXPECT_FALSE(deque.IsEmpty());
    EXPECT_EQ(deque.Size(), 3);
    EXPECT_EQ(deque.Front(), 5);
    EXPECT_EQ(deque.Back(), 20);

    EXPECT_EQ(deque.PopFront(), 5);
    EXPECT_EQ(deque.PopBack(), 20);

    EXPECT_EQ(deque.Size(), 1);
    EXPECT_EQ(deque.Front(), 10);
}

TEST(TDoublyQueueTest, EmptyQueueExceptions) {
    TDoublyQueue<int> deque;
    EXPECT_THROW(deque.PopFront(), std::out_of_range);
    EXPECT_THROW(deque.PopBack(), std::out_of_range);
    EXPECT_THROW(deque.Front(), std::out_of_range);
    EXPECT_THROW(deque.Back(), std::out_of_range);
    EXPECT_TRUE(deque.IsEmpty());
}

TEST(TDoublyQueueTest, CopyAndClear) {
    TDoublyQueue<std::string> deque1;
    deque1.PushBack("Apple");
    deque1.PushBack("Banana");

    TDoublyQueue<std::string> deque2 = deque1;
    EXPECT_EQ(deque2.Size(), 2);
    EXPECT_EQ(deque2.Front(), "Apple");

    deque2.PopFront();
    EXPECT_EQ(deque2.Size(), 1);
    EXPECT_EQ(deque1.Size(), 2);
    EXPECT_EQ(deque1.Front(), "Apple");

    deque1.Clear();
    EXPECT_TRUE(deque1.IsEmpty());
    EXPECT_EQ(deque1.Size(), 0);
}

TEST(TDoublyQueueTest, CanReuseQueueAfterRemovingLastItem) {
    TDoublyQueue<int> queue;
    queue.PushFront(1);
    EXPECT_EQ(queue.PopBack(), 1);
    EXPECT_TRUE(queue.IsEmpty());

    queue.PushBack(2);
    EXPECT_EQ(queue.PopFront(), 2);
    EXPECT_TRUE(queue.IsEmpty());

    queue.PushFront(3);
    EXPECT_EQ(queue.Front(), 3);
    EXPECT_EQ(queue.Back(), 3);
}

TEST(TDoublyQueueTest, MoveTransfersNodes) {
    TDoublyQueue<int> source;
    source.PushFront(1);
    source.PushBack(2);

    TDoublyQueue<int> moved(std::move(source));
    EXPECT_TRUE(source.IsEmpty());
    EXPECT_EQ(moved.Front(), 1);
    EXPECT_EQ(moved.Back(), 2);

    source.PushBack(3);
    source = std::move(moved);
    EXPECT_TRUE(moved.IsEmpty());
    EXPECT_EQ(source.PopFront(), 1);
    EXPECT_EQ(source.PopFront(), 2);
}

TEST(TDoublyListTest, RemoveAndEraseKeepBothLinks) {
    TDoublyList<int> list(std::vector<int>{1, 2, 3, 4, 5});
    EXPECT_TRUE(list.Remove(3));
    EXPECT_FALSE(list.Remove(3));
    list.Erase(0);
    list.Erase(2);
    EXPECT_EQ(list.Size(), 2);
    EXPECT_EQ(list.Front(), 2);
    EXPECT_EQ(list.Back(), 4);

    list.PopBack();
    EXPECT_EQ(list.Back(), 2);
    list.PopFront();
    EXPECT_TRUE(list.IsEmpty());
    EXPECT_THROW(list.Erase(0), std::out_of_range);
}

namespace {
struct ThrowingValue {
    static inline int alive = 0;
    static inline int copiesLeft = -1;

    ThrowingValue() {
        ++alive;
    }

    ThrowingValue(const ThrowingValue&) {
        if (copiesLeft == 0) {
            throw std::runtime_error("Copy failed");
        }
        if (copiesLeft > 0) {
            --copiesLeft;
        }
        ++alive;
    }

    ~ThrowingValue() {
        --alive;
    }
};
}

TEST(TDoublyListTest, FreesPartialCopyWhenElementCopyThrows) {
    const std::vector<ThrowingValue> values(3);
    const TDoublyList<ThrowingValue> source(values);
    TDoublyList<ThrowingValue> destination;
    destination.PushBack(values.front());
    const int aliveBefore = ThrowingValue::alive;

    ThrowingValue::copiesLeft = 1;
    EXPECT_THROW({ TDoublyList<ThrowingValue> list(values); }, std::runtime_error);
    EXPECT_EQ(ThrowingValue::alive, aliveBefore);

    ThrowingValue::copiesLeft = 1;
    EXPECT_THROW({ TDoublyList<ThrowingValue> list(source); }, std::runtime_error);
    EXPECT_EQ(ThrowingValue::alive, aliveBefore);

    ThrowingValue::copiesLeft = 1;
    EXPECT_THROW(destination = source, std::runtime_error);
    EXPECT_EQ(ThrowingValue::alive, aliveBefore);
    EXPECT_EQ(destination.Size(), 1);
    EXPECT_EQ(source.Size(), 3);
    ThrowingValue::copiesLeft = -1;
}
