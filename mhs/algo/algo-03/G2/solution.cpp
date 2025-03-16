#include <algorithm>
#include <iostream>
#include <set>
#include <vector>
#include <tuple>
using namespace std;

int add_interval(set<pair<int, int>> &covered, int l, int r) {
    if (l > r) {
        return 0;
    }

    auto it = covered.lower_bound({l, 0});
    int start = l, end = r;
    vector<pair<int, int>> to_remove;

    if (it != covered.begin()) {
        auto prev_it = prev(it);
        if (prev_it->second >= l) {
            it = prev_it;
        }
    }

    while (it != covered.end() && it->first <= r) {
        start = min(start, it->first);
        end = max(end, it->second);
        to_remove.push_back(*it);
        ++it;
    }

    for (auto &inter : to_remove) {
        covered.erase(inter);
    }

    covered.insert({start, end});

    int total_new = (end - start + 1);
    int total_old = 0;
    for (auto &inter : to_remove) {
        total_old += (inter.second - inter.first + 1);
    }
    return total_new - total_old;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    int M;
    cin >> M;

    vector<tuple<int, int, int>> ops;
    for (int i = 0; i < M; ++i) {
        int c, l, r;
        cin >> c >> l >> r;
        ops.push_back({c, l, r});
    }

    vector<int> result(K + 1, 0);
    set<pair<int, int>> covered;

    for (int i = M - 1; i >= 0; --i) {
        auto [c, l, r] = ops[i];
        int add = add_interval(covered, l, r);
        if (c >= 1 && c <= K) {
            result[c] += add;
        }
    }

    for (int i = 1; i <= K; ++i) {
        cout << result[i] << (i < K ? ' ' : '\n');
    }

    return 0;
}
