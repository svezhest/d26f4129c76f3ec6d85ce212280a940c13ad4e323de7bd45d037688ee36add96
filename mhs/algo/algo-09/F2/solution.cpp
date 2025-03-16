#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> kittens(n);
    for (int i = 0; i < n; i++) {
        cin >> kittens[i];
    }

    sort(kittens.begin(), kittens.end());

    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;

        auto left = lower_bound(kittens.begin(), kittens.end(), l);
        auto right = upper_bound(kittens.begin(), kittens.end(), r);

        cout << (right - left);
        if (i < m - 1) cout << " ";
    }
    cout << endl;

    return 0;
}
