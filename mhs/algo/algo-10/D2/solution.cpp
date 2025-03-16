#include <iostream>
#include <numeric>
#include <vector>

class DSU {
  private:
    std::vector<int> rep;
    std::vector<int> parent;

  public:
    DSU(int n, const std::vector<int> &p, const std::vector<bool> &s)
        : parent(p) {
        rep.resize(n + 1);
        rep[0] = 0;
        for (int i = 1; i <= n; ++i) {
            if (s[i]) {
                rep[i] = i;
            } else {
                rep[i] = parent[i];
            }
        }
    }

    int find(int v) {
        if (rep[v] == v) {
            return v;
        }
        return rep[v] = find(rep[v]);
    }

    void make_healthy(int v) { rep[v] = parent[v]; }
};

void solve() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        int n, q;
        std::cin >> n >> q;

        std::vector<int> parent(n + 1);
        parent[1] = 0;
        for (int i = 2; i <= n; ++i) {
            std::cin >> parent[i];
        }

        std::vector<std::pair<char, int>> queries(q);
        for (int i = 0; i < q; ++i) {
            std::cin >> queries[i].first >> queries[i].second;
        }

        std::vector<bool> is_sick(n + 1, false);
        for (int i = 0; i < q; ++i) {
            if (queries[i].first == '-') {
                is_sick[queries[i].second] = true;
            }
        }
        is_sick[0] = true;
        DSU dsu(n, parent, is_sick);

        std::vector<int> answers;
        for (int i = q - 1; i >= 0; --i) {
            char type = queries[i].first;
            int v = queries[i].second;
            if (type == '?') {
                int sick_anc = dsu.find(v);
                if (sick_anc == 0) {
                    answers.push_back(-1);
                } else {
                    answers.push_back(sick_anc);
                }
            } else {
                dsu.make_healthy(v);
            }
        }

        for (int i = answers.size() - 1; i >= 0; --i) {
            std::cout << answers[i] << (i == 0 ? "" : " ");
        }
        std::cout << "\n";
    }
}

int main() {
    solve();
    return 0;
}
