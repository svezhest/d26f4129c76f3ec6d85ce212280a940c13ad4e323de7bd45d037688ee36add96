#include "lazy_string.hpp"
#include <cstring>
#include <stdexcept>

LazyString::LazyString() = default;

LazyString::LazyString(const char *str) {
    if (str && *str) {
        size_t len = std::strlen(str);
        buffer = SharedBuffer(len + 1);
        std::memcpy(buffer.getData(), str, len + 1);
    }
}

LazyString::LazyString(const LazyString &other) : buffer(other.buffer) {}

LazyString &LazyString::operator=(const LazyString &other) {
    if (this != &other) {
        buffer = other.buffer;
    }
    return *this;
}

LazyString::~LazyString() = default;

const char *LazyString::cStr() const {
    if (buffer.getSize() == 0) {
        static const char empty_str[] = "";
        return empty_str;
    }
    return buffer.getData();
}

size_t LazyString::getSize() const {
    return buffer.getSize() > 0 ? buffer.getSize() - 1 : 0;
}

size_t LazyString::useCount() const { return buffer.useCount(); }

void LazyString::ensureUnique() {
    if (buffer.useCount() > 1) {
        size_t currentSize = buffer.getSize();
        SharedBuffer newBuffer(currentSize);

        if (currentSize > 0) {
            std::memcpy(newBuffer.getData(), buffer.getData(), currentSize);
        }

        buffer = newBuffer;
    }
}

void LazyString::append(const char *str, size_t len) {
    if (len == 0)
        return;

    ensureUnique();

    size_t currentSize = buffer.getSize();
    size_t currentDataSize = currentSize > 0 ? currentSize - 1 : 0;
    size_t newSize = currentDataSize + len + 1;
    SharedBuffer newBuffer(newSize);

    if (currentDataSize > 0) {
        std::memcpy(newBuffer.getData(), buffer.getData(), currentDataSize);
    }

    std::memcpy(newBuffer.getData() + currentDataSize, str, len);
    newBuffer.getData()[currentDataSize + len] = '\0';
    buffer = newBuffer;
}

LazyString &LazyString::operator+=(const char *str) {
    if (str && *str) {
        append(str, std::strlen(str));
    }
    return *this;
}

LazyString operator+(const LazyString &lhs, const char *rhs) {
    LazyString result(lhs);
    result += rhs;
    return result;
}

char LazyString::at(size_t pos) const {
    size_t size = getSize();
    if (pos >= size) {
        throw std::out_of_range("position >= size (" + std::to_string(pos) +
                                " >= " + std::to_string(size) + ")");
    }
    return cStr()[pos];
}

LazyString::CharProxy LazyString::operator[](size_t pos) {
    return CharProxy(*this, pos);
}

const char &LazyString::operator[](size_t pos) const { return cStr()[pos]; }
