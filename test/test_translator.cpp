#include <gtest/gtest.h>
#include "translator.h"

TEST(Translator, tokenize_simple_expression) {
  auto t = Translator::tokenize("12 + 3*(4 - 5)");
  Vector<std::string> expected;
  expected.push_back("12");
  expected.push_back("+");
  expected.push_back("3");
  expected.push_back("*");
  expected.push_back("(");
  expected.push_back("4");
  expected.push_back("-");
  expected.push_back("5");
  expected.push_back(")");
  EXPECT_EQ(t, expected);
}

TEST(Translator, tokenize_number_with_dot) {
  auto t = Translator::tokenize("3.14*2");
  ASSERT_EQ(t.size(), 3u);
  EXPECT_EQ(t[0], "3.14");
  EXPECT_EQ(t[1], "*");
  EXPECT_EQ(t[2], "2");
}

TEST(Translator, tokenize_throws_on_bad_character) {
  EXPECT_THROW(Translator::tokenize("2 + x"), std::invalid_argument);
  EXPECT_THROW(Translator::tokenize("2..3"), std::invalid_argument);
}

TEST(Translator, to_postfix_simple_sum) {
  EXPECT_EQ(Translator::postfixString("1+2"), "1 2 +");
}

TEST(Translator, to_postfix_precedence) {
  EXPECT_EQ(Translator::postfixString("1+2*3"), "1 2 3 * +");
}

TEST(Translator, to_postfix_parentheses) {
  EXPECT_EQ(Translator::postfixString("(1+2)*3"), "1 2 + 3 *");
}

TEST(Translator, to_postfix_nested_parentheses) {
  EXPECT_EQ(Translator::postfixString("((1+2)*(3-4))/5"), "1 2 + 3 4 - * 5 /");
}

TEST(Translator, to_postfix_unary_minus) {
  EXPECT_EQ(Translator::postfixString("-3+5"), "3 u- 5 +");
  EXPECT_EQ(Translator::postfixString("2*-3"), "2 3 u- *");
}

TEST(Translator, to_postfix_throws_on_unbalanced_parentheses) {
  EXPECT_THROW(Translator::postfixString("(1+2"), std::invalid_argument);
  EXPECT_THROW(Translator::postfixString("1+2)"), std::invalid_argument);
}

TEST(Translator, to_postfix_throws_on_bad_expression) {
  EXPECT_THROW(Translator::postfixString("1+"), std::invalid_argument);
  EXPECT_THROW(Translator::postfixString("1 2 +"), std::invalid_argument);
  EXPECT_THROW(Translator::postfixString("()"), std::invalid_argument);
  EXPECT_THROW(Translator::postfixString("*5"), std::invalid_argument);
}

TEST(Translator, evaluate_simple_expressions) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("1+2"), 3.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("10-4"), 6.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("6*7"), 42.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("15/4"), 3.75);
}

TEST(Translator, evaluate_precedence_and_parentheses) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("2+3*4"), 14.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("(2+3)*4"), 20.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("((2+3)*4-2)/6"), 3.0);
}

TEST(Translator, evaluate_unary_minus) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("-3+5"), 2.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("2*-3"), -6.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("-(2+3)"), -5.0);
}

TEST(Translator, evaluate_fractional_numbers) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("1.5*2"), 3.0);
  EXPECT_DOUBLE_EQ(Translator::evaluate("0.5+0.25"), 0.75);
}

TEST(Translator, evaluate_spaces_are_ignored) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("  1  +   2 * 3 "), 7.0);
}

TEST(Translator, evaluate_division_by_zero_throws) {
  EXPECT_THROW(Translator::evaluate("1/0"), std::domain_error);
  EXPECT_THROW(Translator::evaluate("1/(2-2)"), std::domain_error);
}

TEST(Translator, evaluate_bad_postfix_throws) {
  Vector<std::string> bad;
  bad.push_back("1");
  bad.push_back("+");
  EXPECT_THROW(Translator::evaluatePostfix(bad), std::invalid_argument);
}

TEST(Translator, long_expression) {
  EXPECT_DOUBLE_EQ(Translator::evaluate("1+2*3-4/2+(5-1)*2"), 13.0);
}
