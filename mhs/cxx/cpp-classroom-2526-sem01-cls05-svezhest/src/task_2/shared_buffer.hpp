#pragma once
#include <cstddef>

class SharedBuffer {
  public:
    SharedBuffer();

    explicit SharedBuffer(size_t size);

    SharedBuffer(const SharedBuffer &other);

    SharedBuffer &operator=(const SharedBuffer &other);

    ~SharedBuffer();

    char *getData() const;

    size_t getSize() const;

    size_t useCount() const;

  private:
    struct Buffer {
        char *data;
        size_t size;
        size_t refCount;

        Buffer(size_t s) : data(new char[s]()), size(s), refCount(1) {}
        ~Buffer() { delete[] data; }
    };

    Buffer *buffer;
};
