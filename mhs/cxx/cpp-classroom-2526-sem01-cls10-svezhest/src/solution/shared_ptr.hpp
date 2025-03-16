#pragma once

#include <cstddef>
#include <utility>

namespace cls10 {

template <typename T> class weak_ptr;

class ControlBlockBase {
public:
  int shared_count;
  int weak_count;

  ControlBlockBase() : shared_count(1), weak_count(0) {}

  virtual ~ControlBlockBase() = default;

  virtual void *get_pointer() const noexcept = 0;
  virtual void dispose() noexcept = 0;
  virtual void destroy() noexcept = 0;
};

template <typename T> class ControlBlock final : public ControlBlockBase {
  T *ptr_;

public:
  explicit ControlBlock(T *ptr) : ptr_(ptr) {}

  ~ControlBlock() override = default;

  void *get_pointer() const noexcept override { return ptr_; }

  void dispose() noexcept override {
    T *p = ptr_;
    if (p) {
      ptr_ = nullptr;
      delete p;
    }
  }

  void destroy() noexcept override { delete this; }
};

template <typename T> class ControlBlock<T[]> final : public ControlBlockBase {
  T *ptr_;

public:
  explicit ControlBlock(T *ptr) : ptr_(ptr) {}

  ~ControlBlock() override = default;

  void *get_pointer() const noexcept override { return ptr_; }

  void dispose() noexcept override {
    delete[] ptr_;
    ptr_ = nullptr;
  }

  void destroy() noexcept override { delete this; }
};

template <typename T> class shared_ptr {
private:
  T *ptr_;
  ControlBlockBase *cb_;

  shared_ptr(T *ptr, ControlBlockBase *cb) : ptr_(ptr), cb_(cb) {}

  template <typename U> friend class weak_ptr;

public:
  constexpr shared_ptr() noexcept : ptr_(nullptr), cb_(nullptr) {}

  constexpr shared_ptr(std::nullptr_t) noexcept : ptr_(nullptr), cb_(nullptr) {}

  template <typename U>
  explicit shared_ptr(U *ptr)
      : ptr_(ptr),
        cb_(ptr ? new ControlBlock<std::remove_extent_t<U>>(ptr) : nullptr) {}

  shared_ptr(const shared_ptr &other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->shared_count;
    }
  }

  shared_ptr(shared_ptr &&other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
    other.ptr_ = nullptr;
    other.cb_ = nullptr;
  }

  template <typename U>
  shared_ptr(const shared_ptr<U> &other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->shared_count;
    }
  }

  template <typename U>
  shared_ptr(shared_ptr<U> &&other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    other.ptr_ = nullptr;
    other.cb_ = nullptr;
  }

  ~shared_ptr() {
    if (cb_) {
      --cb_->shared_count;
      if (cb_->shared_count == 0) {
        ControlBlockBase *temp_cb = cb_;
        ptr_ = nullptr;
        cb_ = nullptr;
        int weak_count = temp_cb->weak_count;
        temp_cb->dispose();
        if (weak_count == 0) {
          temp_cb->destroy();
        }
      }
    }
  }

  shared_ptr &operator=(const shared_ptr &other) noexcept {
    shared_ptr temp(other);
    swap(temp);
    return *this;
  }

  shared_ptr &operator=(shared_ptr &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      cb_ = other.cb_;
      other.ptr_ = nullptr;
      other.cb_ = nullptr;
    }
    return *this;
  }

  template <typename U>
  shared_ptr &operator=(const shared_ptr<U> &other) noexcept {
    shared_ptr temp(other);
    swap(temp);
    return *this;
  }

  template <typename U> shared_ptr &operator=(shared_ptr<U> &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      cb_ = other.cb_;
      other.ptr_ = nullptr;
      other.cb_ = nullptr;
    }
    return *this;
  }

  T &operator*() const { return *ptr_; }

  T *operator->() const noexcept { return ptr_; }

  T *get() const noexcept { return ptr_; }

  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  void reset() noexcept { shared_ptr().swap(*this); }

  void reset(std::nullptr_t) noexcept { reset(); }

  template <typename U> void reset(U *ptr) { shared_ptr(ptr).swap(*this); }

  void swap(shared_ptr &other) noexcept {
    std::swap(ptr_, other.ptr_);
    std::swap(cb_, other.cb_);
  }

  long use_count() const noexcept { return cb_ ? cb_->shared_count : 0; }

  bool unique() const noexcept { return use_count() == 1; }
};

template <> class shared_ptr<void> {
private:
  void *ptr_;
  ControlBlockBase *cb_;

public:
  constexpr shared_ptr() noexcept : ptr_(nullptr), cb_(nullptr) {}
  constexpr shared_ptr(std::nullptr_t) noexcept : ptr_(nullptr), cb_(nullptr) {}

  template <typename T>
  shared_ptr(const shared_ptr<T> &other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->shared_count;
    }
  }

  shared_ptr(const shared_ptr &other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->shared_count;
    }
  }

  shared_ptr(shared_ptr &&other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
    other.ptr_ = nullptr;
    other.cb_ = nullptr;
  }

  ~shared_ptr() {
    if (cb_) {
      --cb_->shared_count;
      if (cb_->shared_count == 0) {
        cb_->dispose();
        if (cb_->weak_count == 0) {
          cb_->destroy();
        }
      }
    }
  }

  shared_ptr &operator=(const shared_ptr &other) noexcept {
    shared_ptr temp(other);
    swap(temp);
    return *this;
  }

  shared_ptr &operator=(shared_ptr &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      cb_ = other.cb_;
      other.ptr_ = nullptr;
      other.cb_ = nullptr;
    }
    return *this;
  }

  void *get() const noexcept { return ptr_; }

  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  void reset() noexcept { shared_ptr().swap(*this); }

  void swap(shared_ptr &other) noexcept {
    std::swap(ptr_, other.ptr_);
    std::swap(cb_, other.cb_);
  }
};

template <typename T> class weak_ptr {
private:
  T *ptr_;
  ControlBlockBase *cb_;

public:
  constexpr weak_ptr() noexcept : ptr_(nullptr), cb_(nullptr) {}

  weak_ptr(const shared_ptr<T> &other) noexcept
      : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->weak_count;
    }
  }

  weak_ptr(const weak_ptr &other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
    if (cb_) {
      ++cb_->weak_count;
    }
  }

  weak_ptr(weak_ptr &&other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
    other.ptr_ = nullptr;
    other.cb_ = nullptr;
  }

  ~weak_ptr() {
    if (cb_) {
      ControlBlockBase *temp_cb = cb_;
      cb_ = nullptr;
      ptr_ = nullptr;
      --temp_cb->weak_count;
      if (temp_cb->shared_count == 0 && temp_cb->weak_count == 0) {
        temp_cb->destroy();
      }
    }
  }

  weak_ptr &operator=(const weak_ptr &other) noexcept {
    weak_ptr temp(other);
    swap(temp);
    return *this;
  }

  weak_ptr &operator=(weak_ptr &&other) noexcept {
    if (this != &other) {
      reset();
      ptr_ = other.ptr_;
      cb_ = other.cb_;
      other.ptr_ = nullptr;
      other.cb_ = nullptr;
    }
    return *this;
  }

  weak_ptr &operator=(const shared_ptr<T> &other) noexcept {
    weak_ptr temp(other);
    swap(temp);
    return *this;
  }

  void swap(weak_ptr &other) noexcept {
    std::swap(ptr_, other.ptr_);
    std::swap(cb_, other.cb_);
  }

  void reset() noexcept { weak_ptr().swap(*this); }

  bool expired() const noexcept {
    return cb_ == nullptr || cb_->shared_count == 0;
  }

  shared_ptr<T> lock() const noexcept {
    if (cb_ == nullptr || cb_->shared_count == 0) {
      return shared_ptr<T>();
    }

    ControlBlockBase *temp_cb = cb_;

    T *ptr = static_cast<T *>(temp_cb->get_pointer());

    ++temp_cb->shared_count;
    return shared_ptr<T>(ptr, temp_cb);
  }
};

template <typename T, typename... Args>
shared_ptr<T> make_shared(Args &&...args) {
  return shared_ptr<T>(new T(std::forward<Args>(args)...));
}

} // namespace cls10
