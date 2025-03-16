#include <iostream>
#include <set>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<bool>> adj(n + 1, vector<bool>(n + 1, false));
    set<pair<int, int>> edges;

    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        if (a > b)
            swap(a, b);
        edges.insert({a, b});
        adj[a][b] = true;
        adj[b][a] = true;
    }

    long long count = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            if (!adj[i][j])
                continue;
            for (int k = j + 1; k <= n; ++k) {
                if (adj[i][k] && adj[j][k]) {
                    count++;
                }
            }
        }
    }

    cout << count << '\n';

    return 0;
}
