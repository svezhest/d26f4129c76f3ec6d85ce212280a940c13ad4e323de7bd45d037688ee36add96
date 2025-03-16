#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    vector<int> indegree(n + 1, 0);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            dp[v] = max(dp[v], dp[u] + 1);
            indegree[v]--;
            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    int max_path = 0;
    for (int i = 1; i <= n; ++i) {
        max_path = max(max_path, dp[i]);
    }

    cout << max_path << '\n';

    return 0;
}
