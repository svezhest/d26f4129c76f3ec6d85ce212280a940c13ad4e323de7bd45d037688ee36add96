#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

class DSU {
    vector<int> parent, sz;

  public:
    DSU(int n = 0) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int v) {
        if (v == parent[v]) {
            return v;
        }
        return parent[v] = find(parent[v]);
    }
    int unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return sz[a];
        }
        if (sz[a] < sz[b]) {
            swap(a, b);
        }
        parent[b] = a;
        sz[a] += sz[b];
        return sz[a];
    }
    int size(int v) { return sz[find(v)]; }
};

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> p(n, -1);
        for (int i = 1; i < n; ++i) {
            cin >> p[i];
        }

        vector<int> order(n - 1);
        for (int i = 0; i < n - 1; ++i) {
            cin >> order[i];
        }

        DSU dsu(n);
        int cur_max = 1;
        vector<int> ans;
        ans.reserve(n - 1);

        for (int x : order) {
            int new_sz = dsu.unite(x, p[x]);
            if (new_sz > cur_max) {
                cur_max = new_sz;
            }
            ans.push_back(cur_max);
        }

        for (size_t i = 0; i < ans.size(); ++i) {
            if (i) {
                cout << ' ';
            }
            cout << ans[i];
        }
        cout << '\n';
    }
}

int main() {
    solve();
    return 0;
}
