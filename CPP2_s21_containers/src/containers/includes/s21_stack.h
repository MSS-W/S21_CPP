#ifndef S21_STACK_H
#define S21_STACK_H

#include <initializer_list>

#include "s21_list.h"

namespace s21 {

template <typename T>
class stack {
 public:
  // Stack Member type
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = typename list<T>::size_type;

  // Stack Member functions
  stack();
  stack(std::initializer_list<value_type> const &items);
  stack(const stack &s);
  stack(stack &&s) noexcept;
  ~stack();
  stack &operator=(stack &&s) noexcept;

  // Stack Element access
  const_reference top() const;

  // Stack Capacity
  bool empty() const noexcept;
  size_type size() const noexcept;

  // Stack Modifiers
  void push(const_reference value);
  void pop();
  void swap(stack &other);

  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  list<T> cont_;
};

}  // namespace s21

#include "../templates/s21_stack.tpp"
#endif  // S21_STACK_H