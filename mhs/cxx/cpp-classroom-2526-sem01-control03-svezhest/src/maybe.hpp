#pragma once

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace control_03 {

namespace details {
struct in_place_tag {};
} // namespace details

inline constexpr details::in_place_tag in_place_t{};

template <typename T> class alignas(T) maybe {
    static_assert(std::is_destructible_v<T>, "T must be destructible");

  public:
    maybe() noexcept : has_value_(false) {}

    constexpr maybe(const maybe &other) : has_value_(other.has_value_) {
        if (has_value_) {
            new (&storage_) T(other.value());
        }
    }

    maybe(const T &value) : has_value_(true) { new (&storage_) T(value); }

    maybe(maybe &&other) noexcept(std::is_nothrow_move_constructible_v<T>)
        : has_value_(other.has_value_) {
        if (has_value_) {
            new (&storage_) T(std::move(other.value()));
            other.reset();
        }
    }

    maybe(T &&value) : has_value_(true) { new (&storage_) T(std::move(value)); }

    template <typename... Args>
    explicit maybe(details::in_place_tag, Args &&...args) : has_value_(true) {
        new (&storage_) T(std::forward<Args>(args)...);
    }

    ~maybe() noexcept { reset(); }

    maybe &operator=(const maybe &other) {
        if (this == &other)
            return *this;

        if (has_value_) {
            if (other.has_value_) {
                this->value() = other.value();
            } else {
                reset();
            }
        } else {
            if (other.has_value_) {
                new (&storage_) T(other.value());
                has_value_ = true;
            }
        }
        return *this;
    }

    maybe &operator=(const T &value) {
        if (has_value_) {
            this->value() = value;
        } else {
            new (&storage_) T(value);
            has_value_ = true;
        }
        return *this;
    }

    maybe &
    operator=(maybe &&other) noexcept(std::is_nothrow_move_assignable_v<T>) {
        if (this == &other) {
            return *this;
        }

        if (other.has_value_) {
            if (has_value_) {
                this->value() = std::move(other.value());
            } else {
                new (&storage_) T(std::move(other.value()));
                has_value_ = true;
            }
            other.reset();
        } else {
            reset();
        }

        return *this;
    }

    maybe &operator=(T &&value) {
        if (has_value_) {
            this->value() = std::move(value);
        } else {
            new (&storage_) T(std::move(value));
            has_value_ = true;
        }
        return *this;
    }

    void reset() noexcept {
        if (has_value_) {
            value().~T();
            has_value_ = false;
        }
    }

    void reset(const T &value) {
        if (has_value_) {
            this->value().~T();
        }
        new (&storage_) T(value);
        has_value_ = true;
    }

    void reset(T &&value) {
        if (has_value_) {
            this->value().~T();
        }
        new (&storage_) T(std::move(value));
        has_value_ = true;
    }

    template <typename... Args> void emplace(Args &&...args) {
        if (has_value_) {
            value().~T();
        }
        new (&storage_) T(std::forward<Args>(args)...);
        has_value_ = true;
    }

    constexpr T &value() { return *reinterpret_cast<T *>(&storage_); }

    constexpr const T &value() const {
        return *reinterpret_cast<const T *>(&storage_);
    }

    constexpr bool has_value() const noexcept { return has_value_; }

    explicit constexpr operator bool() const noexcept { return has_value_; }

  private:
    alignas(T) std::array<unsigned char, sizeof(T)> storage_;
    bool has_value_;
};

template <typename T> class maybe<T *> {
    T *ptr = nullptr;

  public:
    maybe() noexcept = default;

    maybe(const maybe &) = default;

    maybe(maybe &&) = default;

    maybe(T *p) noexcept : ptr(p) {}

    maybe &operator=(const maybe &) = default;
    maybe &operator=(maybe &&) = default;
    maybe &operator=(T *p) noexcept {
        ptr = p;
        return *this;
    }

    void reset() noexcept { ptr = nullptr; }
    void reset(T *p) noexcept { ptr = p; }

    T *value() { return ptr; }
    T *value() const { return ptr; }

    bool has_value() const noexcept { return ptr != nullptr; }
    explicit operator bool() const noexcept { return has_value(); }
};

} // namespace control_03
