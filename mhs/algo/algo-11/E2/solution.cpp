#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    vector<int> state(n + 1, 0);
    vector<int> parent(n + 1, -1);
    vector<int> next_index(n + 1, 0);
    vector<int> cycle;
    bool found = false;

    for (int start = 1; start <= n && !found; ++start) {
        if (state[start] != 0)
            continue;

        stack<int> st;
        st.push(start);
        state[start] = 1;

        while (!st.empty() && !found) {
            int u = st.top();

            if (next_index[u] < (int)adj[u].size()) {
                int v = adj[u][next_index[u]];
                next_index[u]++;

                if (state[v] == 0) {
                    state[v] = 1;
                    parent[v] = u;
                    st.push(v);
                } else if (state[v] == 1) {
                    vector<int> temp;
                    for (int cur = u; cur != v; cur = parent[cur]) {
                        temp.push_back(cur);
                    }
                    temp.push_back(v);
                    reverse(temp.begin(), temp.end());
                    cycle = temp;
                    found = true;
                }
            } else {
                state[u] = 2;
                st.pop();
            }
        }
    }

    if (!found) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
        for (size_t i = 0; i < cycle.size(); ++i) {
            cout << cycle[i] << (i < cycle.size() - 1 ? ' ' : '\n');
        }
    }

    return 0;
}
