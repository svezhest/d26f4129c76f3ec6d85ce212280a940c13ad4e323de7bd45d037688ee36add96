#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

const double INF = 1e9;

void solve() {
    int H, N;
    cin >> H >> N;

    vector<pair<double, double>> hummocks(N);
    for (int i = 0; i < N; ++i) {
        cin >> hummocks[i].first >> hummocks[i].second;
    }

    int S_idx = N;
    int T_idx = N + 1;
    int num_nodes = N + 2;

    vector<vector<pair<int, double>>> adj(num_nodes);

    auto add_edge = [&](int u, int v, double w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    add_edge(S_idx, T_idx, H);

    for (int i = 0; i < N; ++i) {
        double y = hummocks[i].second;
        add_edge(S_idx, i, y);
        add_edge(i, T_idx, H - y);
    }

    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            double x1 = hummocks[i].first, y1 = hummocks[i].second;
            double x2 = hummocks[j].first, y2 = hummocks[j].second;
            double dist = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
            add_edge(i, j, dist);
        }
    }

    vector<double> dist(num_nodes, INF);
    dist[S_idx] = 0.0;

    priority_queue<pair<double, int>, vector<pair<double, int>>,
                   greater<pair<double, int>>>
        pq;
    pq.push({0.0, S_idx});

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) {
            continue;
        }

        if (u == T_idx) {
            break;
        }

        for (const auto &edge : adj[u]) {
            int v = edge.first;
            double w = edge.second;

            double new_dist = max(dist[u], w);

            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                pq.push({dist[v], v});
            }
        }
    }

    cout << fixed << setprecision(6) << dist[T_idx] << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
