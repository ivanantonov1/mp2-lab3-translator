#include <gtest/gtest.h>
#include "translator.h"

// ------------------------- Queue: циклический буфер -------------------------

TEST(QueueCircular, new_queue_is_empty) {
  Queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueCircular, push_and_front_fifo) {
  Queue<int> q;
  q.push(1);
  q.push(2);
  q.push(3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.size(), 3u);
  q.pop();
  EXPECT_EQ(q.front(), 2);
  q.pop();
  EXPECT_EQ(q.front(), 3);
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueCircular, pop_on_empty_throws) {
  Queue<int> q;
  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueueCircular, wraps_around_buffer) {
  Queue<int> q;
  for (int i = 0; i < 4; ++i) q.push(i);       // 0 1 2 3
  for (int i = 0; i < 2; ++i) q.pop();          // 2 3
  for (int i = 4; i < 8; ++i) q.push(i);        // 2 3 4 5 6 7
  for (int i = 2; i < 8; ++i) {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(q.front(), i);
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(QueueCircular, many_elements_keep_order) {
  Queue<int> q;
  for (int i = 0; i < 100; ++i) q.push(i);
  ASSERT_EQ(q.size(), 100u);
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(q.front(), i);
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(QueueCircular, clear_empties_queue) {
  Queue<int> q;
  q.push(1);
  q.push(2);
  q.clear();
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueCircular, copy_is_independent) {
  Queue<int> a;
  a.push(1);
  a.push(2);
  Queue<int> b(a);
  b.pop();
  EXPECT_EQ(a.size(), 2u);
  EXPECT_EQ(b.size(), 1u);
  EXPECT_EQ(a.front(), 1);
  EXPECT_EQ(b.front(), 2);
}

TEST(QueueCircular, assignment_operator) {
  Queue<int> a;
  a.push(7);
  Queue<int> b;
  b.push(1);
  b.push(2);
  b = a;
  EXPECT_EQ(b.size(), 1u);
  EXPECT_EQ(b.front(), 7);
}

TEST(QueueCircular, equality) {
  Queue<int> a, b;
  a.push(1);
  a.push(2);
  b.push(1);
  b.push(2);
  EXPECT_EQ(a, b);
  b.pop();
  EXPECT_TRUE(a != b);
}

// ------------------------- QueueOnStacks: на двух стеках -------------------------

TEST(QueueOnStacks, new_queue_is_empty) {
  QueueOnStacks<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueOnStacks, fifo_order) {
  QueueOnStacks<int> q;
  q.push(1);
  q.push(2);
  q.push(3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.size(), 3u);
  q.pop();
  EXPECT_EQ(q.front(), 2);
  q.pop();
  EXPECT_EQ(q.front(), 3);
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueOnStacks, interleaved_push_pop) {
  QueueOnStacks<int> q;
  q.push(1);
  q.push(2);
  EXPECT_EQ(q.front(), 1);
  q.pop();
  q.push(3);
  q.push(4);
  EXPECT_EQ(q.front(), 2);
  q.pop();
  EXPECT_EQ(q.front(), 3);
  q.pop();
  EXPECT_EQ(q.front(), 4);
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueOnStacks, pop_on_empty_throws) {
  QueueOnStacks<int> q;
  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueueOnStacks, many_elements_keep_order) {
  QueueOnStacks<int> q;
  for (int i = 0; i < 50; ++i) q.push(i);
  for (int i = 0; i < 50; ++i) {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(q.front(), i);
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(QueueOnStacks, clear_empties_queue) {
  QueueOnStacks<int> q;
  q.push(1);
  q.push(2);
  q.clear();
  EXPECT_TRUE(q.empty());
}

TEST(QueueOnStacks, equality) {
  QueueOnStacks<int> a, b;
  a.push(1);
  a.push(2);
  b.push(1);
  b.push(2);
  EXPECT_EQ(a, b);
  b.pop();
  b.push(3);
  EXPECT_TRUE(a != b);
}
