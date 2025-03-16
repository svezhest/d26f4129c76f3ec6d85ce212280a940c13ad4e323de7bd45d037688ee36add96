#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    sort(a.begin(), a.end());

    int k;
    cin >> k;
    for (int i = 0; i < k; ++i) {
        int L, R;
        cin >> L >> R;
        auto left = lower_bound(a.begin(), a.end(), L);
        auto right = upper_bound(a.begin(), a.end(), R);
        cout << (right - left) << '\n';
    }

    return 0;
}
