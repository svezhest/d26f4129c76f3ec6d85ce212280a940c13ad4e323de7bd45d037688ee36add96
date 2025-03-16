#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

uint32_t a, b;    // Числа из входа
uint32_t cur = 0; // беззнаковое 32-битное число

uint32_t nextRand24() {
    cur = cur * a + b; // вычисляется с переполнениями
    return cur >> 8;   // число от 0 до 2^{24}-1
}
uint32_t nextRand32() {
    uint32_t x = nextRand24(), y = nextRand24();
    return (x << 8) ^ y; // число от 0 до 2^{32}-1
}

void radix_sort(vector<uint32_t> &arr) {
    if (arr.empty()) {
        return;
    }
    vector<uint32_t> temp(arr.size());
    const int bytes = 4;
    const int per_byte = 8;
    for (int shift = 0; shift < bytes * per_byte; shift += per_byte) {
        vector<int> count(256, 0);
        for (uint32_t x : arr) {
            int byte = (x >> shift) & 0xFF;
            count[byte]++;
        }
        for (int i = 1; i < 256; ++i) {
            count[i] += count[i - 1];
        }
        for (int i = arr.size() - 1; i >= 0; --i) {
            int byte = (arr[i] >> shift) & 0xFF;
            temp[--count[byte]] = arr[i];
        }
        arr.swap(temp);
    }
}

int main() {
    int t, n;
    cin >> t >> n;
    cin >> a >> b;

    while (t--) {
        vector<uint32_t> arr(n);
        for (int i = 0; i < n; ++i) {
            arr[i] = nextRand32();
        }

        radix_sort(arr);

        uint64_t sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += static_cast<uint64_t>(arr[i]) * (i + 1);
        }
        cout << sum << endl;
    }

    return 0;
}
