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
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> component(n + 1, 0);
    vector<bool> visited(n + 1, false);
    int comp_id = 0;

    for (int start = 1; start <= n; ++start) {
        if (visited[start])
            continue;

        comp_id++;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (visited[u])
                continue;
            visited[u] = true;
            component[u] = comp_id;

            for (int v : adj[u]) {
                if (!visited[v]) {
                    st.push(v);
                }
            }
        }
    }

    cout << comp_id << '\n';
    for (int i = 1; i <= n; ++i) {
        cout << component[i] << (i < n ? ' ' : '\n');
    }

    return 0;
}
