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

int main() {
    int n;
    cin >> n;
    cin >> a >> b;

    vector<uint32_t> x(n);

    for (int i = 0; i < n; i++) {
        x[i] = nextRand32();
    }

    sort(x.begin(), x.end());

    uint32_t median;
    if (n % 2 == 1) {
        median = x[n / 2];
    } else {
        median = x[n / 2];
    }

    uint64_t total_distance = 0;
    for (int i = 0; i < n; i++) {
        total_distance +=
            abs(static_cast<int64_t>(x[i]) - static_cast<int64_t>(median));
    }

    cout << total_distance << endl;

    return 0;
}