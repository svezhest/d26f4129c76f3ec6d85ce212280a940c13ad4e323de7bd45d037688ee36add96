#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    if (n == 1) {
        cout << 0 << '\n';
        cout << 1 << '\n';
        return 0;
    }

    vector<int> dp(n + 1, -1);
    vector<int> prev(n + 1, -1);

    queue<int> q;
    q.push(1);
    dp[1] = 0;

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        vector<int> next_vals = {curr * 2, curr * 3, curr + 1};

        for (int next : next_vals) {
            if (next <= n && dp[next] == -1) {
                dp[next] = dp[curr] + 1;
                prev[next] = curr;
                q.push(next);
            }
        }
    }

    vector<int> path;
    int curr = n;
    while (curr != -1) {
        path.push_back(curr);
        curr = prev[curr];
    }
    reverse(path.begin(), path.end());

    cout << dp[n] << '\n';
    for (int i = 0; i < path.size(); i++) {
        if (i > 0)
            cout << " ";
        cout << path[i];
    }
    cout << '\n';

    return 0;
}
