#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Pair {
    int first;
    int second;
    int index;

    Pair(int f, int s, int i) : first(f), second(s), index(i) {}
};

bool comparePairs(const Pair &a, const Pair &b) {
    if (a.first != b.first) {
        return a.first < b.first;
    }
    if (a.second != b.second) {
        return a.second < b.second;
    }
    return a.index < b.index;
}

int main() {
    int n;
    cin >> n;

    vector<Pair> pairs;
    pairs.reserve(n);

    for (int i = 0; i < n; ++i) {
        int first, second;
        cin >> first >> second;
        pairs.emplace_back(first, second, i + 1);
    }

    sort(pairs.begin(), pairs.end(), comparePairs);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << pairs[i].index;
    }
    cout << endl;

    return 0;
}