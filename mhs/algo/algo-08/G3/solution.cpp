#include <algorithm>
#include <iostream>
#include <vector>

const int INF = 1e9;

int n, p;
std::vector<std::vector<int>> adj;
std::vector<std::vector<int>> dp;
std::vector<int> subtree_size;

void dfs(int v, int parent) {
    dp[v][1] = 0;
    subtree_size[v] = 1;

    for (int u : adj[v]) {
        if (u == parent) {
            continue;
        }

        dfs(u, v);

        std::vector<int> new_dp(subtree_size[v] + subtree_size[u] + 1, INF);

        for (int i = 1; i <= subtree_size[v]; ++i) {
            if (dp[v][i] == INF) {
                continue;
            }

            new_dp[i] = std::min(new_dp[i], dp[v][i] + 1);

            for (int s = 1; s <= subtree_size[u]; ++s) {
                if (dp[u][s] == INF) {
                    continue;
                }
                new_dp[i + s] = std::min(new_dp[i + s], dp[v][i] + dp[u][s]);
            }
        }

        dp[v] = new_dp;
        subtree_size[v] += subtree_size[u];
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cin >> n >> p;

    adj.resize(n + 1);
    dp.assign(n + 1, std::vector<int>(n + 1, INF));
    subtree_size.resize(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);

    int ans = INF;

    ans = std::min(ans, dp[1][p]);

    for (int i = 2; i <= n; ++i) {
        ans = std::min(ans, dp[i][p] + 1);
    }

    std::cout << ans << "\n";

    return 0;
}
