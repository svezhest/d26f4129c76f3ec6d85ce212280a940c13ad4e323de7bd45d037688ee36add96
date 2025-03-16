#include <iostream>
#include <queue>
#include <vector>
using namespace std;

const int MAXN = 100005;

vector<int> graph[MAXN];
int dist[MAXN];

int main() {
    int n, s, m;
    cin >> n >> s >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        graph[b].push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        dist[i] = -1;
    }
    queue<int> q;
    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << dist[i];
        if (i < n) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}