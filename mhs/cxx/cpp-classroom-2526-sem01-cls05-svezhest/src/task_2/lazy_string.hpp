#pragma once
#include "shared_buffer.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>

class LazyString {
  public:
    LazyString();

    LazyString(const char *str);

    LazyString(const LazyString &other);

    LazyString &operator=(const LazyString &other);

    ~LazyString();

    const char *cStr() const;

    size_t getSize() const;

    size_t useCount() const;

    LazyString &operator+=(const char *str);

    friend LazyString operator+(const LazyString &lhs, const char *rhs);

    char at(size_t pos) const;

    class CharProxy;
    CharProxy operator[](size_t pos);

    const char &operator[](size_t pos) const;

  private:
    SharedBuffer buffer;

    void ensureUnique();

    void append(const char *str, size_t len);
};

class LazyString::CharProxy {
  public:
    CharProxy(LazyString &str, size_t pos) : str(str), pos(pos) {}

    CharProxy &operator=(char c) {
        str.ensureUnique();
        str.buffer.getData()[pos] = c;
        return *this;
    }

    operator char() const { return str.buffer.getData()[pos]; }

    bool operator==(char c) const { return static_cast<char>(*this) == c; }
    bool operator!=(char c) const { return static_cast<char>(*this) != c; }

    CharProxy &operator++() {
        str.ensureUnique();
        ++str.buffer.getData()[pos];
        return *this;
    }

    char operator++(int) {
        str.ensureUnique();
        char old = str.buffer.getData()[pos];
        str.buffer.getData()[pos]++;
        return old;
    }

  private:
    LazyString &str;
    size_t pos;
};
