#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<long long> a(n), c(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        cin >> c[i];

    vector<pair<long long, long long>> jobs;
    jobs.reserve(n);
    for (int i = 0; i < n; ++i) {
        jobs.emplace_back(c[i], a[i]);
    }
    sort(jobs.begin(), jobs.end());
    priority_queue<long long> Q;
    long long cur = 0;
    for (auto [deadline, time] : jobs) {
        cur += time;
        Q.push(time);
        if (cur > deadline) {
            cur -= Q.top();
            Q.pop();
        }
    }

    cout << Q.size() << '\n';
    return 0;
}
