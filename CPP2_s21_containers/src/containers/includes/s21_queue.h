#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include <initializer_list>

#include "s21_list.h"

namespace s21 {

template <typename T>
class queue {
 public:
  // Queue Member type
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = typename list<T>::size_type;

  // Queue Member functions
  queue();
  queue(std::initializer_list<value_type> const &items);
  queue(const queue &q);
  queue(queue &&q) noexcept;
  ~queue();
  queue &operator=(queue &&q) noexcept;

  // Queue Element access
  const_reference front() const;
  const_reference back() const;

  // Queue Capacity
  bool empty() const noexcept;
  size_type size() const noexcept;

  // Queue Modifiers
  void push(const_reference value);
  void pop();
  void swap(queue &other);

  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  list<T> cont_;
};

}  // namespace s21

#include "../templates/s21_queue.tpp"

#endif  // S21_QUEUE_H