#include "array_utils.hpp"
#include <algorithm>

int sum(const_int_pointer_t a, size_t s) {
    int res = 0;
    for (size_t i = 0; i < s; ++i) {
        res += a[i];
    }
    return res;
}

size_t countNumbers(const_int_pointer_t a, size_t s) {
    bool isSeen[10] = {};
    size_t res = 0;

    for (const_int_pointer_t i = a; i != (a + s); i++) {
        int t = *i;
        if (!isSeen[t]) {
            isSeen[t] = 1;
            res++;
        }
    }

    return res;
}

void popZeros(const_int_pointer_t *a, size_t s) {
    size_t j = 0;
    
    for (size_t i = 0; i < s; i++) {
        if (a[i] == nullptr || *a[i] != 0) {
            std::swap(a[j], a[i]);
            j++;
        }
    }
}
