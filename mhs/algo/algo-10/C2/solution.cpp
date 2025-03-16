#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <stack>
#include <string>
#include <vector>
using namespace std;

vector<int> parent;

int find_set(int v) {
    if (v == parent[v])
        return v;
    return parent[v] = find_set(parent[v]);
}

bool union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        parent[a] = b;
        return true;
    }
    return false;
}

pair<int, int> make_edge(int u, int v) {
    if (u > v)
        swap(u, v);
    return {u, v};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    parent.resize(n + 1);
    for (int i = 1; i <= n; ++i)
        parent[i] = i;

    map<pair<int, int>, bool> edge_exists;
    vector<pair<int, int>> edges(m);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        edge_exists[make_edge(u, v)] = true;
    }

    vector<tuple<string, int, int, int>> ops;
    vector<bool> answer(k, false);
    stack<bool> result_stack;

    for (int i = 0; i < k; ++i) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        if (u > v)
            swap(u, v);
        ops.emplace_back(op, u, v, i);
    }

    for (const auto &[op, u, v, idx] : ops) {
        if (op == "cut") {
            edge_exists[make_edge(u, v)] = false;
        }
    }

    for (const auto &[u, v] : edges) {
        int x = u, y = v;
        if (x > y)
            swap(x, y);
        if (edge_exists[make_edge(x, y)]) {
            union_sets(u, v);
        }
    }

    for (int i = k - 1; i >= 0; --i) {
        auto [op, u, v, idx] = ops[i];
        if (op == "cut") {
            union_sets(u, v);
        } else if (op == "ask") {
            bool connected = (find_set(u) == find_set(v));
            result_stack.push(connected);
        }
    }

    while (!result_stack.empty()) {
        cout << (result_stack.top() ? "YES" : "NO") << '\n';
        result_stack.pop();
    }

    return 0;
}