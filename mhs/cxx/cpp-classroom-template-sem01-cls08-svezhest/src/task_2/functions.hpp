#pragma once
#include <cstddef>
#include <iterator>

namespace cls08 {
template <typename Iterator, typename T>
void fill(Iterator begin, Iterator end, const T &value) {
    for (auto it = begin; it != end; ++it) {
        *it = value;
    }
}

template <typename Iterator, typename Generator>
void generate(Iterator begin, Iterator end, Generator gen) {
    for (auto it = begin; it != end; ++it) {
        *it = gen();
    }
}

template <typename InputIterator, typename OutputIterator>
OutputIterator copy(InputIterator src_begin, InputIterator src_end,
                    OutputIterator dst_begin) {
    for (auto it = src_begin; it != src_end; ++it, ++dst_begin) {
        *dst_begin = *it;
    }
    return dst_begin;
}

template <typename Iterator, typename Function>
void for_each(Iterator begin, Iterator end, Function f) {
    for (auto it = begin; it != end; ++it) {
        f(*it);
    }
}
} // namespace cls08
