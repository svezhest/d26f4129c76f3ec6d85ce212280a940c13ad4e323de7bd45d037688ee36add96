#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace mp {

class bignum;

bignum operator+(const bignum &a, const bignum &b);
bignum operator*(const bignum &a, const bignum &b);
bignum operator/(const bignum &n, uint32_t divisor);
bignum operator*(const bignum &n, uint64_t rhs);

std::ostream &operator<<(std::ostream &os, const bignum &n);
std::istream &operator>>(std::istream &is, bignum &n);

class bignum {
  private:
    static constexpr size_t SOO_SIZE = 2;
    bool using_soo;
    size_t size;
    size_t capacity;
    union {
        uint32_t digits[SOO_SIZE];
        uint32_t *heap_digits;
    } data;

    const uint32_t *get() const noexcept {
        if (using_soo) {
            return data.digits;
        } else {
            return data.heap_digits;
        }
    }

    uint32_t *get() noexcept {
        if (using_soo) {
            return data.digits;
        } else {
            return data.heap_digits;
        }
    }

    void free_if_needed() noexcept {
        if (!using_soo && data.heap_digits) {
            delete[] data.heap_digits;
            data.heap_digits = nullptr;
        }
    }

    void normalize() noexcept {
        while (size > 1 && get()[size - 1] == 0) {
            size--;
        }
    }

    void assign_zero() noexcept {
        free_if_needed();
        using_soo = true;
        data.digits[0] = 0;
        data.digits[1] = 0;
        size = 1;
        capacity = SOO_SIZE;
    }

    void allocate_and_copy(const uint32_t *src, size_t n) {
        data.heap_digits = new uint32_t[n];
        std::memcpy(data.heap_digits, src, n * sizeof(uint32_t));
        capacity = n;
    }

    void ensure_capacity(size_t required_size) {
        if (required_size <= capacity) {
            return;
        }

        size_t new_capacity = std::max(required_size, capacity * 2);
        uint32_t *new_digits = new uint32_t[new_capacity];

        std::memcpy(new_digits, get(), size * sizeof(uint32_t));

        free_if_needed();
        using_soo = false;
        data.heap_digits = new_digits;
        capacity = new_capacity;
    }

  public:
    bignum() : using_soo(true), size(1), capacity(SOO_SIZE) {
        data.digits[0] = 0;
        data.digits[1] = 0;
    }

    bignum(uint32_t v) : using_soo(true), size(1), capacity(SOO_SIZE) {
        data.digits[0] = v;
        data.digits[1] = 0;
    }

    explicit bignum(const std::string &str) : bignum() {
        if (str.empty()) {
            return;
        }

        size_t digits_needed = (str.length() * 4) / 9 + 2;
        ensure_capacity(digits_needed);

        for (char c : str) {
            if (std::isdigit(c)) {
                *this = *this * 10 + static_cast<uint32_t>(c - '0');
            }
        }
    }

    bignum(const bignum &other)
        : using_soo(other.using_soo), size(other.size),
          capacity(other.capacity) {
        if (other.using_soo) {
            data.digits[0] = other.data.digits[0];
            data.digits[1] = other.data.digits[1];
        } else {
            allocate_and_copy(other.get(), other.size);
        }
    }

    bignum(bignum &&other) noexcept
        : using_soo(other.using_soo), size(other.size),
          capacity(other.capacity) {
        if (other.using_soo) {
            data.digits[0] = other.data.digits[0];
            data.digits[1] = other.data.digits[1];
        } else {
            data.heap_digits = other.data.heap_digits;
            other.data.heap_digits = nullptr;
            other.using_soo = true;
            other.size = 1;
            other.capacity = SOO_SIZE;
            other.data.digits[0] = 0;
            other.data.digits[1] = 0;
        }
    }

    ~bignum() noexcept { free_if_needed(); }

    bignum &operator=(const bignum &other) {
        if (this == &other) {
            return *this;
        }

        free_if_needed();
        using_soo = other.using_soo;
        size = other.size;
        capacity = other.capacity;

        if (other.using_soo) {
            data.digits[0] = other.data.digits[0];
            data.digits[1] = other.data.digits[1];
        } else {
            allocate_and_copy(other.get(), other.size);
        }
        return *this;
    }

    bignum &operator=(bignum &&other) noexcept {
        if (this == &other) {
            return *this;
        }

        free_if_needed();
        using_soo = other.using_soo;
        size = other.size;
        capacity = other.capacity;

        if (other.using_soo) {
            data.digits[0] = other.data.digits[0];
            data.digits[1] = other.data.digits[1];
        } else {
            data.heap_digits = other.data.heap_digits;
            other.data.heap_digits = nullptr;
            other.using_soo = true;
            other.size = 1;
            other.capacity = SOO_SIZE;
            other.data.digits[0] = 0;
            other.data.digits[1] = 0;
        }
        return *this;
    }

    explicit operator uint32_t() const {
        return static_cast<uint32_t>(get()[0]);
    }

    explicit operator bool() const { return (size > 1) || (get()[0] != 0); }

    std::string to_string() const {
        if (!*this) {
            return "0";
        }

        bignum temp = *this;
        std::string s;
        s.reserve(size * 10);
        while (temp) {
            uint32_t digit = static_cast<uint32_t>(temp % 10);
            s.push_back('0' + static_cast<char>(digit));
            temp = temp / 10;
        }

        std::reverse(s.begin(), s.end());
        return s;
    }

    bignum &operator+=(const bignum &other) {
        const size_t max_size = std::max(size, other.size) + 1;
        ensure_capacity(max_size);

        uint64_t carry = 0;
        for (size_t i = 0; i < max_size; ++i) {
            uint64_t a = 0;
            if (i < size) {
                a = get()[i];
            }
            uint64_t b = 0;
            if (i < other.size) {
                b = other.get()[i];
            }
            uint64_t sum = a + b + carry;
            get()[i] = static_cast<uint32_t>(sum);
            carry = sum >> 32;
        }

        size = max_size;
        normalize();
        return *this;
    }

    friend bignum operator+(const bignum &a, const bignum &b) {
        bignum res = a;
        res += b;
        return res;
    }

    bignum &operator/=(uint32_t divisor) {
        uint64_t rem = 0;
        for (int i = static_cast<int>(size) - 1; i >= 0; --i) {
            uint64_t dividend = (rem << 32) | get()[i];
            get()[i] = static_cast<uint32_t>(dividend / divisor);
            rem = dividend % divisor;
        }
        normalize();
        return *this;
    }

    bignum operator%(uint32_t divisor) const {
        uint64_t rem = 0;
        for (int i = static_cast<int>(size) - 1; i >= 0; --i) {
            uint64_t dividend = (rem << 32) | get()[i];
            rem = dividend % divisor;
        }
        return bignum(static_cast<uint32_t>(rem));
    }

    bignum &operator*=(uint32_t d) {
        if (d == 0) {
            assign_zero();
            return *this;
        }
        if (d == 1) {
            return *this;
        }

        uint64_t carry = 0;
        for (size_t i = 0; i < size; ++i) {
            uint64_t prod = (static_cast<uint64_t>(get()[i]) * d) + carry;
            get()[i] = static_cast<uint32_t>(prod);
            carry = prod >> 32;
        }

        if (carry) {
            ensure_capacity(size + 2);
            get()[size++] = static_cast<uint32_t>(carry);
            if (carry >> 32) {
                get()[size++] = static_cast<uint32_t>(carry >> 32);
            }
        }

        normalize();
        return *this;
    }

    bignum &operator*=(const bignum &other) {
        if (!other) {
            assign_zero();
            return *this;
        }

        if (other.size == 1) {
            return *this *= other.get()[0];
        }

        if (size == 1) {
            uint32_t val = get()[0];
            *this = other;
            return *this *= val;
        }

        bignum result;
        size_t result_size = size + other.size;
        result.ensure_capacity(result_size);

        for (size_t i = 0; i < result_size; ++i) {
            result.get()[i] = 0;
        }

        for (size_t i = 0; i < size; ++i) {
            uint64_t carry = 0;
            for (size_t j = 0; j < other.size; ++j) {
                uint64_t product =
                    static_cast<uint64_t>(get()[i]) * other.get()[j];
                uint64_t sum = product + result.get()[i + j] + carry;

                result.get()[i + j] = static_cast<uint32_t>(sum);

                carry = sum >> 32;
            }

            size_t k = i + other.size;
            while (carry) {
                result.ensure_capacity(k + 1);
                uint64_t sum = result.get()[k] + carry;
                result.get()[k] = static_cast<uint32_t>(sum);
                carry = sum >> 32;
                k++;
            }
        }

        result.size = result_size;
        while (result.size > 1 && result.get()[result.size - 1] == 0) {
            result.size--;
        }

        return *this = result;
    }

    friend bignum operator*(const bignum &a, const bignum &b) {
        bignum res = a;
        res *= b;
        return res;
    }

    friend std::ostream &operator<<(std::ostream &os, const bignum &n) {
        return os << n.to_string();
    }

    friend std::istream &operator>>(std::istream &is, bignum &n) {
        std::string s;
        is >> s;
        n = bignum(s);
        return is;
    }
};

inline bignum operator/(const bignum &n, uint32_t divisor) {
    bignum result = n;
    result /= divisor;
    return result;
}

inline bignum operator*(const bignum &n, uint64_t rhs) {
    bignum result = n;
    return result *= rhs;
}

class polynomial {
    std::vector<uint32_t> coeffs;

    static std::pair<uint32_t, int> parse_term(std::string_view sv) {
        auto x_pos = sv.find('*');
        uint32_t coeff = 1;
        if (x_pos != std::string_view::npos) {
            std::string c_str(sv.substr(0, x_pos));
            if (!c_str.empty()) {
                coeff = static_cast<uint32_t>(std::stoul(c_str));
            }
        } else {
            return {static_cast<uint32_t>(std::stoul(std::string(sv))), 0};
        }
        auto exp_str = sv.substr(sv.find('^') + 1);
        int exp = std::stoi(std::string(exp_str));
        return {coeff, exp};
    }

  public:
    explicit polynomial(const std::string &s) {
        std::string_view sv(s);
        size_t pos = 0;
        while (pos < sv.size()) {
            size_t next = sv.find('+', pos);
            if (next == std::string_view::npos) {
                next = sv.size();
            }
            auto term = sv.substr(pos, next - pos);
            if (!term.empty()) {
                auto [c, e] = parse_term(term);
                if (e >= static_cast<int>(coeffs.size())) {
                    coeffs.resize(static_cast<size_t>(e) + 1, 0);
                }
                coeffs[static_cast<size_t>(e)] = c;
            }
            pos = next + 1;
        }
    }

    uint32_t at(size_t i) const {
        if (i < coeffs.size()) {
            return coeffs[i];
        } else {
            return 0;
        }
    }

    uint32_t &at(size_t i) {
        if (i >= coeffs.size()) {
            coeffs.resize(i + 1, 0);
        }
        return coeffs[i];
    }

    template <typename T> T operator()(const T &x) const {
        if (coeffs.empty()) {
            return T(0);
        }

        T res = coeffs.back();
        for (int i = static_cast<int>(coeffs.size()) - 2; i >= 0; --i) {
            res = res * x + T(coeffs[i]);
        }
        return res;
    }
};

} // namespace mp
