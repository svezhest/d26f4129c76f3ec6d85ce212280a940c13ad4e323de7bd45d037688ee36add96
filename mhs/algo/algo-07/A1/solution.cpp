#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    vector<int> dp(n + 1, 0);

    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1] + a[i];

        if (i >= 2) {
            dp[i] = max(dp[i], dp[i - 2] + a[i]);
        }
    }

    cout << dp[n] << endl;

    return 0;
}
