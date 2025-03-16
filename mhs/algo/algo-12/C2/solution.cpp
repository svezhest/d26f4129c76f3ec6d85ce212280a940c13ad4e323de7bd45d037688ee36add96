#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

const int MAXN = 5005;
const long long INF = 1e18;

vector<pair<int, int>> graph[MAXN];
int parent[MAXN];

long long dijkstra(int start, int target, int n) {
    vector<long long> dist(n + 1, INF);
    for (int i = 1; i <= n; i++)
        parent[i] = -1;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<>>
        pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != dist[u])
            continue;

        for (auto &edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist[target];
}

int main() {
    int n, m;
    cin >> n >> m;
    
    // Clear the graph
    for (int i = 1; i <= n; i++) {
        graph[i].clear();
    }
    
    int s, f;
    cin >> s >> f;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    long long dist = dijkstra(s, f, n);
    if (dist == INF) {
        cout << -1 << endl;
        return 0;
    }

    cout << dist << endl;

    vector<int> path;
    for (int v = f; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i < path.size() - 1)
            cout << " ";
    }
    cout << endl;

    return 0;
}
