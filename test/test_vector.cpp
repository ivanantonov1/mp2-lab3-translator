#include <gtest/gtest.h>
#include "translator.h"

TEST(Vector, default_constructor_is_empty) {
  Vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0u);
}

TEST(Vector, push_back_grows_vector) {
  Vector<int> v;
  for (int i = 0; i < 10; ++i) v.push_back(i);
  ASSERT_EQ(v.size(), 10u);
  for (int i = 0; i < 10; ++i) EXPECT_EQ(v[i], i);
}

TEST(Vector, pop_back_removes_last) {
  Vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.pop_back();
  ASSERT_EQ(v.size(), 1u);
  EXPECT_EQ(v.back(), 1);
  v.pop_back();
  EXPECT_TRUE(v.empty());
  EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(Vector, front_and_back) {
  Vector<int> v;
  v.push_back(5);
  v.push_back(7);
  EXPECT_EQ(v.front(), 5);
  EXPECT_EQ(v.back(), 7);
}

TEST(Vector, at_throws_out_of_range) {
  Vector<int> v(3);
  v[1] = 42;
  EXPECT_EQ(v.at(1), 42);
  EXPECT_THROW(v.at(3), std::out_of_range);
}

TEST(Vector, copy_constructor_makes_independent_copy) {
  Vector<int> a;
  a.push_back(1);
  a.push_back(2);
  Vector<int> b(a);
  b[0] = 100;
  EXPECT_EQ(a[0], 1);
  EXPECT_EQ(b[0], 100);
  EXPECT_TRUE(a != b);
}

TEST(Vector, assignment_operator) {
  Vector<int> a;
  a.push_back(1);
  Vector<int> b;
  b.push_back(9);
  b.push_back(8);
  b = a;
  EXPECT_EQ(b.size(), 1u);
  EXPECT_EQ(b[0], 1);
  EXPECT_EQ(a, b);
}

TEST(Vector, self_assignment_is_safe) {
  Vector<int> a;
  a.push_back(3);
  a = a;
  ASSERT_EQ(a.size(), 1u);
  EXPECT_EQ(a[0], 3);
}

TEST(Vector, move_constructor_transfers_data) {
  Vector<int> a;
  a.push_back(4);
  Vector<int> b(std::move(a));
  EXPECT_TRUE(a.empty());
  ASSERT_EQ(b.size(), 1u);
  EXPECT_EQ(b[0], 4);
}

TEST(Vector, equality_and_inequality) {
  Vector<int> a, b;
  a.push_back(1);
  a.push_back(2);
  b.push_back(1);
  b.push_back(2);
  EXPECT_EQ(a, b);
  b[1] = 3;
  EXPECT_TRUE(a != b);
  b.pop_back();
  EXPECT_TRUE(a != b);
}

TEST(Vector, resize_fills_with_value) {
  Vector<int> v;
  v.resize(4, 7);
  ASSERT_EQ(v.size(), 4u);
  for (size_t i = 0; i < 4; ++i) EXPECT_EQ(v[i], 7);
  v.resize(2);
  EXPECT_EQ(v.size(), 2u);
}

TEST(Vector, clear_empties_vector) {
  Vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.clear();
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0u);
}

TEST(Vector, works_with_strings) {
  Vector<std::string> v;
  v.push_back("abc");
  v.push_back("def");
  EXPECT_EQ(v[1], "def");
  EXPECT_EQ(v.size(), 2u);
}
