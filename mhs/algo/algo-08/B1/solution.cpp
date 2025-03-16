#include <algorithm>
#include <bitset>
#include <climits>
#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 13;
const int INF = 1e9;

int n;
int dist[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
int parent[1 << MAXN][MAXN];
int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> dist[i][j];
        }
    }

    for (int mask = 0; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {
            dp[mask][i] = INF;
            parent[mask][i] = -1;
        }
    }

    for (int i = 0; i < n; i++) {
        dp[1 << i][i] = 0;
    }

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u)))
                continue;
            if (dp[mask][u] == INF)
                continue;

            for (int v = 0; v < n; v++) {
                if (mask & (1 << v))
                    continue;
                int new_mask = mask | (1 << v);
                int new_cost = dp[mask][u] + dist[u][v];
                if (new_cost < dp[new_mask][v]) {
                    dp[new_mask][v] = new_cost;
                    parent[new_mask][v] = u;
                }
            }
        }
    }

    int full_mask = (1 << n) - 1;
    int min_cost = INF;
    int end_city = 0;
    for (int i = 0; i < n; i++) {
        if (dp[full_mask][i] < min_cost) {
            min_cost = dp[full_mask][i];
            end_city = i;
        }
    }

    vector<int> path;
    int mask = full_mask;
    int cur = end_city;
    while (cur != -1) {
        path.push_back(cur);
        int prev = parent[mask][cur];
        if (prev == -1)
            break;
        mask ^= (1 << cur);
        cur = prev;
    }
    reverse(path.begin(), path.end());

    cout << min_cost << endl;
    for (int i = 0; i < n; i++) {
        cout << path[i] + 1 << (i == n - 1 ? "\n" : " ");
    }

    return 0;
}