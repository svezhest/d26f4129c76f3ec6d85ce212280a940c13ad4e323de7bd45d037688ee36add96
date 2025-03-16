#include "compute_fib.hpp"
#include <fstream>
#include <stdexcept>

int64_t compute_fib() {
    int64_t n;
    std::ifstream in("input.txt");

    if (!in) {
        throw std::runtime_error("Failed to open input.txt");
    }

    if (!(in >> n)) {
        throw std::runtime_error("Failed to read n from input.txt");
    }

    if (n < 0) {
        throw std::invalid_argument("Negative n is not allowed (input.txt)");
    }

    if (n == 0) {
        return 0;
    }
    
    if (n == 1) {
        return 1;
    }

    int64_t a = 0, b = 1;
    for (int64_t i = 2; i <= n; ++i) {
        int64_t c = a + b;
        a = b;
        b = c;
    }
    return b;
}
