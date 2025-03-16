#include <algorithm>
#include <iostream>
#include <set>
#include <stack>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1), adjT(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adjT[v].push_back(u);
    }

    vector<bool> visited(n + 1, false);
    vector<int> order;
    stack<int> st;

    for (int i = 1; i <= n; ++i) {
        if (visited[i])
            continue;
        st.push(i);
        while (!st.empty()) {
            int u = st.top();
            visited[u] = true;
            bool done = true;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    st.push(v);
                    visited[v] = true;
                    done = false;
                    break;
                }
            }
            if (done) {
                st.pop();
                order.push_back(u);
            }
        }
    }

    fill(visited.begin(), visited.end(), false);
    vector<int> comp(n + 1, -1);
    int comp_id = 0;

    for (int i = n - 1; i >= 0; --i) {
        int start = order[i];
        if (visited[start])
            continue;

        stack<int> st2;
        st2.push(start);
        visited[start] = true;
        comp[start] = comp_id;

        while (!st2.empty()) {
            int u = st2.top();
            st2.pop();

            for (int v : adjT[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    comp[v] = comp_id;
                    st2.push(v);
                }
            }
        }
        comp_id++;
    }

    set<pair<int, int>> cond_edges;
    for (int u = 1; u <= n; ++u) {
        for (int v : adj[u]) {
            if (comp[u] != comp[v]) {
                cond_edges.insert({comp[u], comp[v]});
            }
        }
    }

    cout << cond_edges.size() << '\n';

    return 0;
}
