#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

uint32_t a, b;
uint32_t cur = 0;

uint32_t nextRand24() {
    cur = cur * a + b;
    return cur >> 8;
}

uint32_t nextRand32() {
    uint32_t x = nextRand24(), y = nextRand24();
    return (x << 8) ^ y;
}

int partition(vector<uint32_t> &arr, int left, int right) {
    uint32_t pivot = arr[right];

    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[right]);
    return i + 1;
}

uint32_t quickselect(vector<uint32_t> &arr, int left, int right, int k) {
    if (left == right) {
        return arr[left];
    }

    int pivot_index = partition(arr, left, right);

    if (k == pivot_index) {
        return arr[k];
    } else if (k < pivot_index) {
        return quickselect(arr, left, pivot_index - 1, k);
    } else {
        return quickselect(arr, pivot_index + 1, right, k);
    }
}

int main() {
    int n, q;
    cin >> n >> q;
    cin >> a >> b;

    cur = 0;

    vector<uint32_t> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = nextRand32();
    }

    uint32_t result = quickselect(arr, 0, n - 1, q - 1);

    cout << result << endl;

    return 0;
}
