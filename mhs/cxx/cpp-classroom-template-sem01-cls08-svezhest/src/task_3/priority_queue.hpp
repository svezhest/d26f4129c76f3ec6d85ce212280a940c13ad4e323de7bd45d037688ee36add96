#pragma once
#include <algorithm>
#include <functional>
#include <vector>

namespace cls08 {
template <typename T, typename Compare = std::less<T>> class priority_queue {
  private:
    std::vector<T> data;
    Compare comp;

  public:
    priority_queue() : data(), comp() {}

    explicit priority_queue(const Compare &cmp) : data(), comp(cmp) {}

    priority_queue(const priority_queue &other)
        : data(other.data), comp(other.comp) {}

    priority_queue &operator=(const priority_queue &other) {
        if (this != &other) {
            data = other.data;
            comp = other.comp;
        }
        return *this;
    }

    ~priority_queue() = default;

    void push(const T &value) {
        data.push_back(value);
        std::push_heap(data.begin(), data.end(), comp);
    }

    void pop() {
        std::pop_heap(data.begin(), data.end(), comp);
        data.pop_back();
    }

    const T &front() const { return data.front(); }

    size_t size() const { return data.size(); }

    bool empty() const { return data.empty(); }
};
} // namespace cls08
