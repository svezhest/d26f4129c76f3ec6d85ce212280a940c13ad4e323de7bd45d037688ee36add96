#pragma once

#include <cstddef>
#include <utility>

namespace cls10 {

template <typename T> class unique_ptr {
private:
  T *ptr_;

public:
  constexpr unique_ptr() noexcept : ptr_(nullptr) {}

  constexpr unique_ptr(std::nullptr_t) noexcept : ptr_(nullptr) {}

  explicit unique_ptr(T *ptr) noexcept : ptr_(ptr) {}

  ~unique_ptr() { delete ptr_; }

  unique_ptr(unique_ptr &&other) noexcept : ptr_(other.ptr_) {
    other.ptr_ = nullptr;
  }

  unique_ptr &operator=(unique_ptr &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      other.ptr_ = nullptr;
    }
    return *this;
  }

  unique_ptr(const unique_ptr &) = delete;
  unique_ptr &operator=(const unique_ptr &) = delete;

  T &operator*() const { return *ptr_; }

  T *operator->() const noexcept { return ptr_; }

  T *get() const noexcept { return ptr_; }

  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  void reset(T *ptr = nullptr) noexcept {
    T *old_ptr = ptr_;
    ptr_ = ptr;
    delete old_ptr;
  }

  T *release() noexcept {
    T *ptr = ptr_;
    ptr_ = nullptr;
    return ptr;
  }
};

template <typename T, typename... Args>
unique_ptr<T> make_unique(Args &&...args) {
  return unique_ptr<T>(new T(std::forward<Args>(args)...));
}

template <typename T> class unique_ptr<T[]> {
private:
  T *ptr_;

public:
  constexpr unique_ptr() noexcept : ptr_(nullptr) {}
  constexpr unique_ptr(std::nullptr_t) noexcept : ptr_(nullptr) {}
  explicit unique_ptr(T *ptr) noexcept : ptr_(ptr) {}

  ~unique_ptr() { delete[] ptr_; }

  unique_ptr(unique_ptr &&other) noexcept : ptr_(other.ptr_) {
    other.ptr_ = nullptr;
  }

  unique_ptr &operator=(unique_ptr &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      other.ptr_ = nullptr;
    }
    return *this;
  }

  unique_ptr(const unique_ptr &) = delete;
  unique_ptr &operator=(const unique_ptr &) = delete;

  T &operator[](size_t i) const { return ptr_[i]; }

  T *get() const noexcept { return ptr_; }

  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  void reset(T *ptr = nullptr) noexcept {
    T *old_ptr = ptr_;
    ptr_ = ptr;
    delete[] old_ptr;
  }

  T *release() noexcept {
    T *ptr = ptr_;
    ptr_ = nullptr;
    return ptr;
  }
};

} // namespace cls10
