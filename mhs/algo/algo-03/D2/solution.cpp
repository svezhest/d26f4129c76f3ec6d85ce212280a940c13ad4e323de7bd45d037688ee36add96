#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    map<int, vector<int>> indices;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        indices[a[i]].push_back(i);
    }

    int q;
    cin >> q;
    string result;

    for (int i = 0; i < q; ++i) {
        int l, r, x;
        cin >> l >> r >> x;
        l--;
        r--;
        auto &vec = indices[x];
        auto it = lower_bound(vec.begin(), vec.end(), l);
        if (it != vec.end() && *it <= r) {
            result += '1';
        } else {
            result += '0';
        }
    }

    cout << result << '\n';

    return 0;
}
