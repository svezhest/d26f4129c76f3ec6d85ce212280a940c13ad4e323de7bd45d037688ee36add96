#pragma once

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

namespace utils {

class bad_whatever_cast : public std::bad_cast {
public:
  [[nodiscard]] constexpr const char *what() const noexcept override {
    return "Bad whatever_cast";
  }
};

class whatever;

template <typename T> [[nodiscard]] T *whatever_cast(whatever *);
template <typename T> [[nodiscard]] const T *whatever_cast(const whatever *);
template <typename T> [[nodiscard]] T whatever_cast(whatever &);
template <typename T> [[nodiscard]] T whatever_cast(const whatever &);

class whatever {
public:
  constexpr whatever() = default;

  template <typename T> whatever(T &&value) {
    using DecayedT = std::decay_t<T>;

    if constexpr (std::is_same_v<DecayedT, whatever>) {
      if (value.p_holder_ != nullptr) {
        p_holder_ = std::unique_ptr<holder_base>(value.p_holder_->clone());
      } else {
        p_holder_ = nullptr;
      }
    } else if constexpr (std::is_array_v<DecayedT>) {
      using ElementType = std::remove_extent_t<DecayedT>;
      using PointerType = ElementType *;
      p_holder_ = std::make_unique<holder<PointerType>>(&value[0]);
    } else {
      static_assert(std::is_copy_constructible_v<DecayedT>, "Stored type must be copy-constructible");
      p_holder_ = std::make_unique<holder<DecayedT>>(std::forward<T>(value));
    }
  }

  ~whatever() = default;

  whatever(const whatever &other) {
    if (other.p_holder_ != nullptr) {
      p_holder_ = std::unique_ptr<holder_base>(other.p_holder_->clone());
    }
  }

  whatever(whatever &&other) noexcept = default;

  whatever &operator=(whatever other) {
    swap(*this, other);
    return *this;
  }

  [[nodiscard]] constexpr bool empty() const { return p_holder_ == nullptr; }

  void clear() { p_holder_.reset(); }

  friend constexpr void swap(whatever &lhs, whatever &rhs) noexcept {
    std::swap(lhs.p_holder_, rhs.p_holder_);
  }

  template <typename T, typename U> friend T *whatever_cast_impl(U *);
  template <typename T> friend T *whatever_cast(whatever *);
  template <typename T> friend const T *whatever_cast(const whatever *);
  template <typename T> friend T whatever_cast(whatever &);
  template <typename T> friend T whatever_cast(const whatever &);

  [[nodiscard]] const std::type_info &get_stored_type() const {
    if (p_holder_ == nullptr) {
      return typeid(void);
    }
    return p_holder_->type();
  }

private:
  struct holder_base {
    virtual ~holder_base() = default;
    virtual holder_base *clone() const = 0;
    virtual const std::type_info &type() const = 0;
  };

  template <typename T> struct holder : public holder_base {
    T value_;

    template <typename U>
    constexpr explicit holder(U &&val) : value_(std::forward<U>(val)) {}

    holder_base *clone() const override { return new holder(value_); }

    const std::type_info &type() const override { return typeid(T); }
  };

  std::unique_ptr<holder_base> p_holder_;

  template <typename T, typename U> static T *get_value_impl(U *w) {
    if (w == nullptr || w->p_holder_ == nullptr) {
      return nullptr;
    }

    using DecayedT = std::decay_t<T>;
    const std::type_info &stored_type = w->p_holder_->type();
    const std::type_info &requested_type = typeid(DecayedT);

    if (stored_type == requested_type) {
      auto *specific_holder =
          static_cast<holder<DecayedT> *>(w->p_holder_.get());
      return &(specific_holder->value_);
    }

    return nullptr;
  }

  template <typename T> static T *get_value(whatever *w) {
    return get_value_impl<T>(w);
  }

  template <typename T> static const T *get_value(const whatever *w) {
    return get_value_impl<const T>(w);
  }
};

template <typename T, typename U> [[nodiscard]] T *whatever_cast_impl(U *w) {
  return whatever::get_value<T>(w);
}

template <typename T> [[nodiscard]] T *whatever_cast(whatever *w) {
  return whatever_cast_impl<T>(w);
}

template <typename T> [[nodiscard]] const T *whatever_cast(const whatever *w) {
  return whatever_cast_impl<const T>(w);
}

template <typename T, typename U> [[nodiscard]] T whatever_cast_impl(U &w) {
  using DecayedT = std::decay_t<T>;
  using PointerType =
      std::conditional_t<std::is_const_v<std::remove_reference_t<U>>,
                         const DecayedT *, DecayedT *>;
  PointerType ptr = whatever_cast<DecayedT>(&w);
  if (ptr == nullptr) {
    throw bad_whatever_cast();
  }
  return *ptr;
}

template <typename T> [[nodiscard]] T whatever_cast(whatever &w) {
  return whatever_cast_impl<T>(w);
}

template <typename T> [[nodiscard]] T whatever_cast(const whatever &w) {
  return whatever_cast_impl<T>(w);
}

} // namespace utils
