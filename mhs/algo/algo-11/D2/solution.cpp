#include <algorithm>
#include <iostream>
#include <stack>
#include <unordered_set>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    vector<int> parent(n + 1, -1);
    vector<bool> visited(n + 1, false);
    stack<int> st;

    st.push(s);
    visited[s] = true;

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                st.push(v);
                if (v == t) {
                    while (!st.empty())
                        st.pop();
                    break;
                }
            }
        }
    }

    if (!visited[t]) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> path;
    for (int u = t; u != -1; u = parent[u]) {
        path.push_back(u);
    }
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << (i < path.size() - 1 ? ' ' : '\n');
    }

    return 0;
}
