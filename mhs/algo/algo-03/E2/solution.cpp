#include <iostream>
#include <vector>
using namespace std;

bool can_cut(const vector<long long> &ropes, long long len, int k) {
    if (len == 0) {
        return true;
    }
    int count = 0;
    for (long long rope : ropes) {
        count += rope / len;
    }
    return count >= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> ropes(n);
    for (int i = 0; i < n; ++i) {
        cin >> ropes[i];
    }

    long long left = 0;
    long long right = 1e9;

    while (left < right) {
        long long mid = (left + right + 1) / 2;
        if (can_cut(ropes, mid, k)) {
            left = mid;
        } else {
            right = mid - 1;
        }
    }

    cout << left << '\n';

    return 0;
}
