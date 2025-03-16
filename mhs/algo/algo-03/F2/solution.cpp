#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int T = 600;
    int n = 30000;
    set<int> freeBlocks;
    for (int i = 1; i <= n; ++i)
        freeBlocks.insert(i);

    vector<int> expiry(n + 1, 0);
    using Pair = pair<int, int>;
    priority_queue<Pair, vector<Pair>, greater<Pair>> pq;

    int curTime;
    char op;
    ostringstream out;
    while (cin >> curTime >> op) {
        while (!pq.empty() && pq.top().first <= curTime) {
            int expMoment = pq.top().first;
            int block = pq.top().second;
            pq.pop();
            if (expiry[block] == expMoment) {
                expiry[block] = 0;
                freeBlocks.insert(block);
            }
        }

        if (op == '+') {
            int block = *freeBlocks.begin();
            freeBlocks.erase(freeBlocks.begin());
            expiry[block] = curTime + T;
            pq.emplace(expiry[block], block);
            out << block << '\n';
        } else {
            int block;
            cin >> block;
            if (expiry[block] > 0) {
                out << "+\n";
                expiry[block] = curTime + T;
                pq.emplace(expiry[block], block);
            } else {
                out << "-\n";
            }
        }
    }

    cout << out.str();
    return 0;
}
