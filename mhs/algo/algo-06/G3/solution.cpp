#include <algorithm>
#include <iostream>
#include <set>
#include <tuple>
#include <vector>

using namespace std;

struct Reindeer {
    int a, idx;
    Reindeer(int a, int idx) : a(a), idx(idx) {}
};

struct Elf {
    int b, idx;
    Elf(int b, int idx) : b(b), idx(idx) {}

    bool operator<(const Elf &other) const {
        if (b != other.b) {
            return b < other.b;
        }
        return idx < other.idx;
    }
};

int main() {
    int m, n;
    cin >> m >> n;

    vector<int> a_list(m);
    vector<int> b_list(n);

    for (int i = 0; i < m; ++i) {
        cin >> a_list[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b_list[i];
    }

    vector<pair<int, int>> reindeer;
    for (int i = 0; i < m; ++i) {
        reindeer.push_back({a_list[i], i + 1});
    }
    sort(reindeer.begin(), reindeer.end());

    vector<pair<int, int>> elves;
    for (int i = 0; i < n; ++i) {
        elves.push_back({b_list[i], i + 1});
    }
    sort(elves.begin(), elves.end());

    vector<int> sorted_a;
    for (const auto &r : reindeer) {
        sorted_a.push_back(r.first);
    }

    int low = 0, high = min(m, n / 2);
    int best_k = 0;
    int best_i0 = 0;

    while (low <= high) {
        int k = (low + high) / 2;

        if (k == 0) {
            best_k = 0;
            best_i0 = 0;
            low = k + 1;
            continue;
        }

        vector<int> L(k);
        vector<int> R(k);
        for (int j = 0; j < k; ++j) {
            L[j] = elves[j].first;
            R[j] = elves[n - k + j].first;
        }

        vector<int> D(k);
        vector<int> E(k);

        for (int j = 0; j < k; ++j) {
            auto it = upper_bound(sorted_a.begin(), sorted_a.end(), L[j]);
            int left_index = it - sorted_a.begin();
            D[j] = left_index - j;

            it = lower_bound(sorted_a.begin(), sorted_a.end(), R[j]);
            int right_index = it - sorted_a.begin() - 1;
            E[j] = right_index - j;
        }

        int L0 = *max_element(D.begin(), D.end());
        int R0 = *min_element(E.begin(), E.end());

        if (L0 <= R0 && L0 >= 0 && L0 <= m - k) {
            best_k = k;
            best_i0 = L0;
            low = k + 1;
        } else {
            high = k - 1;
        }
    }

    cout << best_k << endl;
    for (int j = 0; j < best_k; ++j) {
        int reindeer_index = reindeer[best_i0 + j].second;
        int left_elf_index = elves[j].second;
        int right_elf_index = elves[n - best_k + j].second;
        cout << reindeer_index << " " << left_elf_index << " "
             << right_elf_index << endl;
    }

    return 0;
}
