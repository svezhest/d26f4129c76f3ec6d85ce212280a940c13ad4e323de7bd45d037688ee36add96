#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 19;

int n, m;
int in_degree[1 << MAXN];
long long dp[1 << MAXN];
int main() {
    cin >> n >> m;

    vector<int> dependencies(n, 0);
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        x--;
        y--;
        dependencies[y] |= (1 << x);
    }

    dp[0] = 1;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == 0)
            continue;

        for (int i = 0; i < n; i++) {
            if (mask & (1 << i))
                continue;
            if ((dependencies[i] & ~mask) == 0) {
                dp[mask | (1 << i)] += dp[mask];
            }
        }
    }

    cout << dp[(1 << n) - 1] << endl;

    return 0;
}
