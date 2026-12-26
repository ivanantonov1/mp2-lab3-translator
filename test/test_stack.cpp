#include <gtest/gtest.h>
#include "translator.h"

TEST(Stack, new_stack_is_empty) {
  Stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0u);
}

TEST(Stack, push_and_top) {
  Stack<int> s;
  s.push(1);
  s.push(2);
  EXPECT_EQ(s.top(), 2);
  EXPECT_EQ(s.size(), 2u);
}

TEST(Stack, pop_removes_last) {
  Stack<int> s;
  s.push(10);
  s.push(20);
  s.pop();
  EXPECT_EQ(s.top(), 10);
  s.pop();
  EXPECT_TRUE(s.empty());
}

TEST(Stack, pop_on_empty_throws) {
  Stack<int> s;
  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(Stack, top_on_empty_throws) {
  Stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(Stack, lifo_order) {
  Stack<int> s;
  for (int i = 0; i < 5; ++i) s.push(i);
  for (int i = 4; i >= 0; --i) {
    EXPECT_EQ(s.top(), i);
    s.pop();
  }
  EXPECT_TRUE(s.empty());
}

TEST(Stack, clear_empties_stack) {
  Stack<int> s;
  s.push(1);
  s.push(2);
  s.clear();
  EXPECT_TRUE(s.empty());
}

TEST(Stack, equality_of_stacks) {
  Stack<int> a, b;
  a.push(1);
  a.push(2);
  b.push(1);
  b.push(2);
  EXPECT_EQ(a, b);
  b.push(3);
  EXPECT_TRUE(a != b);
}

TEST(Stack, works_with_strings) {
  Stack<std::string> s;
  s.push("one");
  s.push("two");
  EXPECT_EQ(s.top(), "two");
  s.pop();
  EXPECT_EQ(s.top(), "one");
}
