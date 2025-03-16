#include "shared_buffer.hpp"

SharedBuffer::SharedBuffer() : buffer(nullptr) {}

SharedBuffer::SharedBuffer(size_t size) {
    if (size == 0) {
        buffer = nullptr;
    } else {
        buffer = new Buffer(size);
    }
}

SharedBuffer::SharedBuffer(const SharedBuffer &other) : buffer(other.buffer) {
    if (buffer) {
        ++buffer->refCount;
    }
}

SharedBuffer &SharedBuffer::operator=(const SharedBuffer &other) {
    if (this != &other) {
        if (buffer && --buffer->refCount == 0) {
            delete buffer;
        }

        buffer = other.buffer;
        if (buffer) {
            ++buffer->refCount;
        }
    }
    return *this;
}

SharedBuffer::~SharedBuffer() {
    if (buffer && --buffer->refCount == 0) {
        delete buffer;
    }
}

char *SharedBuffer::getData() const { return buffer ? buffer->data : nullptr; }

size_t SharedBuffer::getSize() const { return buffer ? buffer->size : 0; }

size_t SharedBuffer::useCount() const { return buffer ? buffer->refCount : 1; }
