#include <algorithm>
#include <climits>
#include <iostream>
#include <set>
#include <vector>

using namespace std;
typedef long long ll;

struct SegmentData {
    ll max_val = 0;
    int max_idx = -1;
    ll second_max = 0;
    int second_max_idx = -1;
};

SegmentData mergeNodes(const SegmentData &left, const SegmentData &right) {
    vector<pair<ll, int>> candidates;

    candidates.emplace_back(left.max_val, left.max_idx);
    if (left.second_max_idx != -1) {
        candidates.emplace_back(left.second_max, left.second_max_idx);
    }

    candidates.emplace_back(right.max_val, right.max_idx);
    if (right.second_max_idx != -1) {
        candidates.emplace_back(right.second_max, right.second_max_idx);
    }

    sort(candidates.begin(), candidates.end(),
         [](const pair<ll, int> &a, const pair<ll, int> &b) {
             if (a.first != b.first) {
                 return a.first > b.first;
             }
             return a.second < b.second;
         });

    SegmentData result;
    result.max_val = candidates[0].first;
    result.max_idx = candidates[0].second;

    if (candidates.size() > 1) {
        result.second_max = candidates[1].first;
        result.second_max_idx = candidates[1].second;
    }

    return result;
}

class SegmentTree {
  private:
    int size;
    vector<SegmentData> tree;

    void buildTree(const vector<ll> &values, int node, int left, int right) {
        if (left == right) {
            tree[node].max_val = values[left];
            tree[node].max_idx = left;
        } else {
            int mid = (left + right) / 2;
            buildTree(values, node * 2, left, mid);
            buildTree(values, node * 2 + 1, mid + 1, right);
            tree[node] = mergeNodes(tree[node * 2], tree[node * 2 + 1]);
        }
    }

    void updateTree(int node, int left, int right, int position, ll value) {
        if (left == right) {
            tree[node].max_val = value;
            tree[node].max_idx = position;
            tree[node].second_max = 0;
            tree[node].second_max_idx = -1;
        } else {
            int mid = (left + right) / 2;
            if (position <= mid) {
                updateTree(node * 2, left, mid, position, value);
            } else {
                updateTree(node * 2 + 1, mid + 1, right, position, value);
            }
            tree[node] = mergeNodes(tree[node * 2], tree[node * 2 + 1]);
        }
    }

    SegmentData queryTree(int node, int left, int right, int query_left,
                          int query_right) {
        if (query_left > query_right) {
            return SegmentData();
        }
        if (left == query_left && right == query_right) {
            return tree[node];
        }

        int mid = (left + right) / 2;
        SegmentData left_data =
            queryTree(node * 2, left, mid, query_left, min(mid, query_right));
        SegmentData right_data =
            queryTree(node * 2 + 1, mid + 1, right, max(query_left, mid + 1),
                      query_right);
        return mergeNodes(left_data, right_data);
    }

  public:
    SegmentTree(int n) : size(n), tree(4 * n) {}

    void build(const vector<ll> &values) { buildTree(values, 1, 0, size - 1); }

    void update(int position, ll value) {
        updateTree(1, 0, size - 1, position, value);
    }

    SegmentData query(int left, int right) {
        return queryTree(1, 0, size - 1, left, right);
    }
};

struct Edge {
    int from, to;
    ll weight;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<ll> values(n);
    ll total_sum = 0, max_value = 0;

    for (int i = 0; i < n; ++i) {
        cin >> values[i];
        total_sum += values[i];
        max_value = max(max_value, values[i]);
    }

    ll max_edges = min(total_sum / 2, total_sum - max_value);

    vector<ll> degrees(n);
    for (int i = 0; i < n; ++i) {
        degrees[i] = min(values[i], max_edges);
    }

    ll degree_sum = 0;
    for (ll degree : degrees) {
        degree_sum += degree;
    }

    ll excess = degree_sum - 2 * max_edges;
    for (int i = n - 1; i >= 0 && excess > 0; --i) {
        ll reduction = min(excess, degrees[i]);
        degrees[i] -= reduction;
        excess -= reduction;
    }

    ll total_degree = 2 * max_edges;

    SegmentTree seg_tree(n);
    seg_tree.build(degrees);

    set<int> active_nodes;
    for (int i = 0; i < n; ++i) {
        if (degrees[i] > 0) {
            active_nodes.insert(i);
        }
    }

    vector<Edge> edges;

    for (int i = 0; i < n - 1; ++i) {
        while (degrees[i] > 0) {
            auto next_it = active_nodes.lower_bound(i + 1);
            if (next_it == active_nodes.end()) {
                break;
            }

            SegmentData seg_data = seg_tree.query(i + 1, n - 1);

            int best_candidate;
            ll other_max_degree;

            if (total_degree > 2 * seg_data.max_val) {
                best_candidate = *next_it;
                other_max_degree = (best_candidate == seg_data.max_idx)
                                       ? seg_data.second_max
                                       : seg_data.max_val;
            } else {
                best_candidate = seg_data.max_idx;
                other_max_degree = seg_data.second_max;
            }

            ll max_possible = (total_degree - 2 * other_max_degree) / 2;
            ll edge_weight =
                min({degrees[i], degrees[best_candidate], max_possible});

            if (edge_weight <= 0) {
                break;
            }

            edges.push_back({i + 1, best_candidate + 1, edge_weight});
            degrees[i] -= edge_weight;
            degrees[best_candidate] -= edge_weight;
            total_degree -= 2 * edge_weight;

            seg_tree.update(i, degrees[i]);
            seg_tree.update(best_candidate, degrees[best_candidate]);

            if (degrees[i] == 0) {
                active_nodes.erase(i);
            }
            if (degrees[best_candidate] == 0) {
                active_nodes.erase(best_candidate);
            }
        }
    }

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        if (a.from != b.from) {
            return a.from < b.from;
        }
        return a.to < b.to;
    });

    cout << edges.size() << '\n';
    for (const auto &edge : edges) {
        cout << edge.from << ' ' << edge.to << ' ' << edge.weight << '\n';
    }

    return 0;
}
