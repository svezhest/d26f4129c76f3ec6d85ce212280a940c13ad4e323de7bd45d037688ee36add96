#include "concat.hpp"

char const *concat(const char a[], size_t a_size, const char b[], size_t b_size,
                   size_t &concat_size) {
    concat_size = a_size + b_size;
    char *result = new char[concat_size]();

    for (size_t idx = 0; idx < a_size; ++idx) {
        result[idx] = a[idx];
    }

    for (size_t idx = 0; idx < b_size; ++idx) {
        result[a_size + idx] = b[idx];
    }

    return result;
}
