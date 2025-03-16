#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

const int MAXN = 100005;
const long long INF = 1e18;

vector<pair<int, int>> graph[MAXN];
long long dijkstra(int start, int target, int n) {
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<pair<long long, int>>>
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
                pq.push({dist[v], v});
            }
        }
    }

    return dist[target] == INF ? -1 : dist[target];
}

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        graph[i].clear();
    }

    int s, t;
    cin >> s >> t;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    cout << dijkstra(s, t, n) << endl;
    return 0;
}
