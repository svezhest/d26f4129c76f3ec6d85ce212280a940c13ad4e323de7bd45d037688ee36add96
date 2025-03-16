#include "find_nearest_same.hpp"

ptrdiff_t findNearestSame(const char* s, const char* c) {
    ptrdiff_t r = 0;
    for (char*  i = (char*)(c + 1); *i != '\0'; i++) {
        if (*i == *c) {
            r = i - c;
            break;
        }
    }

    ptrdiff_t l = 0;
    for (char* i = (char*)(c - 1); i != s - 1; i--) {
        if (*i == *c) {
            l = i - c;
            break;
        }
    }

    if (r != 0 && l != 0) {
        if (-l < r) {
            return l;
        }
        return r;
    }

    if (r != 0) {
        return r;
    }

    if (l != 0) {
        return l;
    }

    return 0;
}
