#pragma once
#include <cstddef>
#include <cstdint>

namespace cls08 {
template <size_t N> struct FibonacciNumber {
    static constexpr size_t value =
        FibonacciNumber<N - 1>::value + FibonacciNumber<N - 2>::value;
};

template <> struct FibonacciNumber<0> {
    static constexpr size_t value = 0;
};

template <> struct FibonacciNumber<1> {
    static constexpr size_t value = 1;
};
} // namespace cls08
