#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge &other) const { return w < other.w; }
};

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }

    sort(edges.begin(), edges.end());

    parent.resize(n);
    for (int i = 0; i < n; ++i)
        parent[i] = i;

    long long total_weight = 0;
    int edges_used = 0;

    for (const Edge &e : edges) {
        if (union_sets(e.u, e.v)) {
            total_weight += e.w;
            edges_used++;
            if (edges_used == n - 1)
                break;
        }
    }

    cout << total_weight << '\n';

    return 0;
}
