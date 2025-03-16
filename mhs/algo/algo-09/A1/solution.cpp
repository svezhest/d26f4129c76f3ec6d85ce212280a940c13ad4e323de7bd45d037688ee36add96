#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Dwarf {
    int id;
    long long a;
    long long b;
    long long key;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    long long total = 0;
    for (long long x : a)
        total += x;

    vector<Dwarf> d;
    d.reserve(n);
    for (int i = 0; i < n; ++i) {
        d.push_back({i, a[i], b[i], a[i] + b[i]});
    }

    sort(d.begin(), d.end(), [](const Dwarf &lhs, const Dwarf &rhs) {
        if (lhs.key != rhs.key) {
            return lhs.key > rhs.key;
        }
        return lhs.id < rhs.id;
    });

    vector<int> answer;
    answer.reserve(n);
    long long cur = 0;
    for (const Dwarf &dw : d) {
        cur += dw.a;
        if (cur < total - dw.b + 1) {
            cout << "-1\n";
            return 0;
        }
        answer.push_back(dw.id + 1);
    }

    for (size_t i = 0; i < answer.size(); ++i) {
        if (i) {
            cout << ' ';
        }
        cout << answer[i];
    }
    cout << '\n';
    return 0;
}
