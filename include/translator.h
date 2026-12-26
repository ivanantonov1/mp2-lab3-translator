#pragma once
// Лабораторная работа 3.
// translator.h — классы Vector, Stack, Queue (циклический буфер и на двух стеках)
// и класс Translator: перевод арифметического выражения из инфиксной записи
// в постфиксную (обратная польская запись) и вычисление его значения.

#include <cctype>
#include <cmath>
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

// ===========================================================================
// Vector<T> — динамический массив
// ===========================================================================
template <typename T>
class Vector {
  T* data_ = nullptr;
  size_t size_ = 0;
  size_t cap_ = 0;

  void reallocate(size_t newCap) {
    T* nd = new T[newCap];
    try {
      for (size_t i = 0; i < size_; ++i) nd[i] = std::move_if_noexcept(data_[i]);
    } catch (...) {
      delete[] nd;
      throw;
    }
    delete[] data_;
    data_ = nd;
    cap_ = newCap;
  }

 public:
  Vector() = default;

  explicit Vector(size_t n)
      : data_(n ? new T[n]() : nullptr), size_(n), cap_(n) {}

  Vector(const Vector& o)
      : data_(o.size_ ? new T[o.size_] : nullptr), size_(o.size_), cap_(o.size_) {
    try {
      for (size_t i = 0; i < size_; ++i) data_[i] = o.data_[i];
    } catch (...) {
      delete[] data_;
      throw;
    }
  }

  Vector(Vector&& o) noexcept : data_(o.data_), size_(o.size_), cap_(o.cap_) {
    o.data_ = nullptr;
    o.size_ = 0;
    o.cap_ = 0;
  }

  ~Vector() { delete[] data_; }

  Vector& operator=(const Vector& o) {
    if (this != &o) {
      Vector tmp(o);
      swap(tmp);
    }
    return *this;
  }

  Vector& operator=(Vector&& o) noexcept {
    if (this != &o) {
      delete[] data_;
      data_ = o.data_;
      size_ = o.size_;
      cap_ = o.cap_;
      o.data_ = nullptr;
      o.size_ = 0;
      o.cap_ = 0;
    }
    return *this;
  }

  void swap(Vector& o) noexcept {
    std::swap(data_, o.data_);
    std::swap(size_, o.size_);
    std::swap(cap_, o.cap_);
  }

  size_t size() const noexcept { return size_; }
  bool empty() const noexcept { return size_ == 0; }
  size_t capacity() const noexcept { return cap_; }

  T& at(size_t i) {
    if (i >= size_) throw std::out_of_range("Vector: index out of range");
    return data_[i];
  }
  const T& at(size_t i) const {
    if (i >= size_) throw std::out_of_range("Vector: index out of range");
    return data_[i];
  }

  T& operator[](size_t i) { return data_[i]; }
  const T& operator[](size_t i) const { return data_[i]; }

  T& front() {
    if (size_ == 0) throw std::out_of_range("Vector: empty");
    return data_[0];
  }
  const T& front() const {
    if (size_ == 0) throw std::out_of_range("Vector: empty");
    return data_[0];
  }

  T& back() {
    if (size_ == 0) throw std::out_of_range("Vector: empty");
    return data_[size_ - 1];
  }
  const T& back() const {
    if (size_ == 0) throw std::out_of_range("Vector: empty");
    return data_[size_ - 1];
  }

  void push_back(const T& v) {
    if (size_ == cap_) reallocate(cap_ ? cap_ * 2 : 4);
    data_[size_++] = v;
  }
  void push_back(T&& v) {
    if (size_ == cap_) reallocate(cap_ ? cap_ * 2 : 4);
    data_[size_++] = std::move(v);
  }

  void pop_back() {
    if (size_ == 0) throw std::out_of_range("Vector: empty");
    --size_;
  }

  void clear() noexcept { size_ = 0; }

  void resize(size_t n, const T& val = T()) {
    if (n > cap_) reallocate(n);
    for (size_t i = size_; i < n; ++i) data_[i] = val;
    size_ = n;
  }

  bool operator==(const Vector& o) const {
    if (size_ != o.size_) return false;
    for (size_t i = 0; i < size_; ++i)
      if (!(data_[i] == o.data_[i])) return false;
    return true;
  }
  bool operator!=(const Vector& o) const { return !(*this == o); }

  T* begin() noexcept { return data_; }
  T* end() noexcept { return data_ + size_; }
  const T* begin() const noexcept { return data_; }
  const T* end() const noexcept { return data_ + size_; }

  friend std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << "{ ";
    for (size_t i = 0; i < v.size_; ++i) os << v.data_[i] << ' ';
    os << '}';
    return os;
  }
};

// ===========================================================================
// Stack<T> — стек на динамическом массиве
// ===========================================================================
template <typename T>
class Stack {
  Vector<T> data_;

 public:
  Stack() = default;

  void push(const T& v) { data_.push_back(v); }
  void push(T&& v) { data_.push_back(std::move(v)); }

  void pop() {
    if (data_.empty()) throw std::out_of_range("Stack: empty");
    data_.pop_back();
  }

  T& top() {
    if (data_.empty()) throw std::out_of_range("Stack: empty");
    return data_.back();
  }
  const T& top() const {
    if (data_.empty()) throw std::out_of_range("Stack: empty");
    return data_.back();
  }

  size_t size() const noexcept { return data_.size(); }
  bool empty() const noexcept { return data_.empty(); }
  void clear() noexcept { data_.clear(); }

  bool operator==(const Stack& o) const { return data_ == o.data_; }
  bool operator!=(const Stack& o) const { return !(*this == o); }
};

// ===========================================================================
// Queue<T> — очередь на циклическом буфере
// ===========================================================================
template <typename T>
class Queue {
  T* buf_ = nullptr;
  size_t cap_ = 0;
  size_t head_ = 0;
  size_t count_ = 0;

  void reallocate(size_t newCap) {
    T* nb = new T[newCap];
    try {
      for (size_t i = 0; i < count_; ++i)
        nb[i] = std::move_if_noexcept(buf_[(head_ + i) % cap_]);
    } catch (...) {
      delete[] nb;
      throw;
    }
    delete[] buf_;
    buf_ = nb;
    cap_ = newCap;
    head_ = 0;
  }

 public:
  Queue() = default;

  Queue(const Queue& o) : cap_(o.cap_), head_(o.head_), count_(o.count_) {
    if (cap_) {
      buf_ = new T[cap_];
      try {
        for (size_t i = 0; i < cap_; ++i) buf_[i] = o.buf_[i];
      } catch (...) {
        delete[] buf_;
        throw;
      }
    }
  }

  Queue(Queue&& o) noexcept
      : buf_(o.buf_), cap_(o.cap_), head_(o.head_), count_(o.count_) {
    o.buf_ = nullptr;
    o.cap_ = 0;
    o.head_ = 0;
    o.count_ = 0;
  }

  ~Queue() { delete[] buf_; }

  Queue& operator=(const Queue& o) {
    if (this != &o) {
      Queue tmp(o);
      swap(tmp);
    }
    return *this;
  }

  Queue& operator=(Queue&& o) noexcept {
    if (this != &o) {
      delete[] buf_;
      buf_ = o.buf_;
      cap_ = o.cap_;
      head_ = o.head_;
      count_ = o.count_;
      o.buf_ = nullptr;
      o.cap_ = 0;
      o.head_ = 0;
      o.count_ = 0;
    }
    return *this;
  }

  void swap(Queue& o) noexcept {
    std::swap(buf_, o.buf_);
    std::swap(cap_, o.cap_);
    std::swap(head_, o.head_);
    std::swap(count_, o.count_);
  }

  void push(const T& v) {
    if (count_ == cap_) reallocate(cap_ ? cap_ * 2 : 4);
    buf_[(head_ + count_) % cap_] = v;
    ++count_;
  }
  void push(T&& v) {
    if (count_ == cap_) reallocate(cap_ ? cap_ * 2 : 4);
    buf_[(head_ + count_) % cap_] = std::move(v);
    ++count_;
  }

  void pop() {
    if (count_ == 0) throw std::out_of_range("Queue: empty");
    head_ = (head_ + 1) % cap_;
    --count_;
  }

  T& front() {
    if (count_ == 0) throw std::out_of_range("Queue: empty");
    return buf_[head_];
  }
  const T& front() const {
    if (count_ == 0) throw std::out_of_range("Queue: empty");
    return buf_[head_];
  }

  T& back() {
    if (count_ == 0) throw std::out_of_range("Queue: empty");
    return buf_[(head_ + count_ - 1) % cap_];
  }
  const T& back() const {
    if (count_ == 0) throw std::out_of_range("Queue: empty");
    return buf_[(head_ + count_ - 1) % cap_];
  }

  size_t size() const noexcept { return count_; }
  bool empty() const noexcept { return count_ == 0; }
  size_t capacity() const noexcept { return cap_; }

  void clear() noexcept {
    head_ = 0;
    count_ = 0;
  }

  bool operator==(const Queue& o) const {
    if (count_ != o.count_) return false;
    for (size_t i = 0; i < count_; ++i)
      if (!(buf_[(head_ + i) % cap_] == o.buf_[(o.head_ + i) % o.cap_]))
        return false;
    return true;
  }
  bool operator!=(const Queue& o) const { return !(*this == o); }
};

// ===========================================================================
// QueueOnStacks<T> — очередь, реализованная на двух стеках
// ===========================================================================
template <typename T>
class QueueOnStacks {
  Stack<T> in_;
  Stack<T> out_;

  void pour() {
    if (out_.empty()) {
      while (!in_.empty()) {
        out_.push(in_.top());
        in_.pop();
      }
    }
  }

 public:
  QueueOnStacks() = default;

  void push(const T& v) { in_.push(v); }
  void push(T&& v) { in_.push(std::move(v)); }

  void pop() {
    pour();
    if (out_.empty()) throw std::out_of_range("QueueOnStacks: empty");
    out_.pop();
  }

  T& front() {
    pour();
    if (out_.empty()) throw std::out_of_range("QueueOnStacks: empty");
    return out_.top();
  }
  const T& front() const {
    const_cast<QueueOnStacks*>(this)->pour();
    if (out_.empty()) throw std::out_of_range("QueueOnStacks: empty");
    return out_.top();
  }

  size_t size() const noexcept { return in_.size() + out_.size(); }
  bool empty() const noexcept { return in_.empty() && out_.empty(); }
  void clear() noexcept {
    in_.clear();
    out_.clear();
  }

  bool operator==(const QueueOnStacks& o) const {
    if (size() != o.size()) return false;
    QueueOnStacks a(*this), b(o);
    for (size_t i = 0; i < size(); ++i) {
      if (!(a.front() == b.front())) return false;
      a.pop();
      b.pop();
    }
    return true;
  }
  bool operator!=(const QueueOnStacks& o) const { return !(*this == o); }
};

// ===========================================================================
// Translator — перевод инфиксного выражения в постфиксное и вычисление
// Поддерживаются: целые и дробные числа, + - * /, скобки, унарный минус.
// ===========================================================================
class Translator {
 public:
  using TokenList = Vector<std::string>;

  // Разбить строку на токены: числа, операторы, скобки
  static TokenList tokenize(const std::string& expr) {
    TokenList tokens;
    size_t i = 0;
    while (i < expr.size()) {
      unsigned char c = static_cast<unsigned char>(expr[i]);
      if (std::isspace(c)) {
        ++i;
        continue;
      }
      if (std::isdigit(c) || c == '.') {
        size_t j = i;
        bool dot = false;
        while (j < expr.size() &&
               (std::isdigit(static_cast<unsigned char>(expr[j])) ||
                expr[j] == '.')) {
          if (expr[j] == '.') {
            if (dot) throw std::invalid_argument("Translator: bad number");
            dot = true;
          }
          ++j;
        }
        tokens.push_back(expr.substr(i, j - i));
        i = j;
        continue;
      }
      if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') {
        tokens.push_back(std::string(1, expr[i]));
        ++i;
        continue;
      }
      throw std::invalid_argument(std::string("Translator: unexpected character '") +
                                  expr[i] + "'");
    }
    return tokens;
  }

  // Инфиксная запись -> постфиксная (алгоритм сортировочной станции)
  static TokenList toPostfix(const std::string& expr) {
    return toPostfix(tokenize(expr));
  }

  static TokenList toPostfix(const TokenList& tokens) {
    TokenList output;
    Stack<std::string> ops;
    bool expectOperand = true;

    for (size_t i = 0; i < tokens.size(); ++i) {
      const std::string& t = tokens[i];
      if (isNumber(t)) {
        if (!expectOperand) throw std::invalid_argument("Translator: two operands in a row");
        output.push_back(t);
        expectOperand = false;
      } else if (t == "(") {
        if (!expectOperand) throw std::invalid_argument("Translator: '(' after operand");
        ops.push(t);
      } else if (t == ")") {
        if (expectOperand) throw std::invalid_argument("Translator: empty parentheses");
        while (!ops.empty() && ops.top() != "(") {
          output.push_back(ops.top());
          ops.pop();
        }
        if (ops.empty()) throw std::invalid_argument("Translator: unbalanced parentheses");
        ops.pop();  // снимаем '('
      } else if (isOperator(t)) {
        std::string op = t;
        if (expectOperand) {
          if (t == "-") {
            op = UNARY_MINUS;  // унарный минус
          } else if (t != "+") {
            throw std::invalid_argument("Translator: operator without left operand");
          } else {
            // унарный плюс просто игнорируем
            continue;
          }
        }
        while (!ops.empty() && ops.top() != "(" && isOperator(ops.top())) {
          const std::string& top = ops.top();
          if (precedence(top) > precedence(op) ||
              (precedence(top) == precedence(op) && !isRightAssoc(op))) {
            output.push_back(top);
            ops.pop();
          } else {
            break;
          }
        }
        ops.push(op);
        expectOperand = true;
      } else {
        throw std::invalid_argument("Translator: unknown token '" + t + "'");
      }
    }
    if (expectOperand) throw std::invalid_argument("Translator: expression ends with operator");
    while (!ops.empty()) {
      if (ops.top() == "(") throw std::invalid_argument("Translator: unbalanced parentheses");
      output.push_back(ops.top());
      ops.pop();
    }
    return output;
  }

  // Вычислить значение постфиксного выражения
  static double evaluatePostfix(const TokenList& postfix) {
    Stack<double> st;
    for (size_t i = 0; i < postfix.size(); ++i) {
      const std::string& t = postfix[i];
      if (isNumber(t)) {
        st.push(std::stod(t));
      } else if (t == UNARY_MINUS) {
        if (st.empty()) throw std::invalid_argument("Translator: bad postfix expression");
        double a = st.top();
        st.pop();
        st.push(-a);
      } else if (isOperator(t)) {
        if (st.size() < 2) throw std::invalid_argument("Translator: bad postfix expression");
        double b = st.top();
        st.pop();
        double a = st.top();
        st.pop();
        if (t == "+") st.push(a + b);
        else if (t == "-") st.push(a - b);
        else if (t == "*") st.push(a * b);
        else {
          if (b == 0.0) throw std::domain_error("Translator: division by zero");
          st.push(a / b);
        }
      } else {
        throw std::invalid_argument("Translator: unknown token '" + t + "'");
      }
    }
    if (st.size() != 1) throw std::invalid_argument("Translator: bad postfix expression");
    return st.top();
  }

  // Полный перевод: строка -> значение
  static double evaluate(const std::string& expr) {
    return evaluatePostfix(toPostfix(expr));
  }

  // Склеить постфиксную запись в строку через пробел
  static std::string join(const TokenList& tokens) {
    std::string res;
    for (size_t i = 0; i < tokens.size(); ++i) {
      if (i) res += ' ';
      res += tokens[i];
    }
    return res;
  }

  // Постфиксная запись в виде строки
  static std::string postfixString(const std::string& expr) {
    return join(toPostfix(expr));
  }

 private:
  static constexpr const char* UNARY_MINUS = "u-";

  static bool isNumber(const std::string& t) {
    if (t.empty()) return false;
    bool dot = false;
    for (char c : t) {
      if (c == '.') {
        if (dot) return false;
        dot = true;
      } else if (!std::isdigit(static_cast<unsigned char>(c))) {
        return false;
      }
    }
    return t != ".";
  }

  static bool isOperator(const std::string& t) {
    return t == "+" || t == "-" || t == "*" || t == "/" || t == UNARY_MINUS;
  }

  static int precedence(const std::string& op) {
    if (op == UNARY_MINUS) return 3;
    if (op == "*" || op == "/") return 2;
    return 1;  // + -
  }

  static bool isRightAssoc(const std::string& op) { return op == UNARY_MINUS; }
};
