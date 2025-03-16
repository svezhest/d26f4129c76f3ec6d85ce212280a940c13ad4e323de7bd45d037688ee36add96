#include "int_vector.hpp"

void pushBack(IntVector &v, int value) {
    if (v.data == nullptr) {
        v.capacity_ = 1;
        v.data = new int[v.capacity_]();
    } else if (v.size == v.capacity_) {
        size_t new_capacity = v.capacity_ * 2;
        int *temp = new int[new_capacity]();
        for (size_t j = 0; j < v.size; ++j) {
            temp[j] = v.data[j];
        }
        delete[] v.data;
        v.data = temp;
        v.capacity_ = new_capacity;
    }
    v.data[v.size] = value;
    ++v.size;
}

void popBack(IntVector &v) {
    if (v.size != 0) {
        --v.size;
    }
}

void deallocate(IntVector &v) {
    delete[] v.data;
    v.data = nullptr;
    v.size = 0;
    v.capacity_ = 0;
}
