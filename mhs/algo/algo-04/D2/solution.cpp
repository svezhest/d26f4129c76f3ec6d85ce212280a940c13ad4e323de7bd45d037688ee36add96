#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, w;
    cin >> n >> w;

    vector<int> coins(n);
    for (int i = 0; i < n; ++i) {
        cin >> coins[i];
    }

    sort(coins.rbegin(), coins.rend());

    vector<int> result;
    int remaining = w;

    for (int coin : coins) {
        while (remaining >= coin) {
            result.push_back(coin);
            remaining -= coin;
        }
    }

    cout << result.size() << '\n';
    for (int i = 0; i < result.size(); ++i) {
        if (i > 0)
            cout << ' ';
        cout << result[i];
    }
    cout << '\n';

    return 0;
}
