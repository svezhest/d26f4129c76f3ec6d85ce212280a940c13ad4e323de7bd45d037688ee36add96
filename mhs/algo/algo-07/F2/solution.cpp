#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }

    vector<vector<int>> dp(n, vector<int>(m, 0));

    dp[0][0] = 0;

    for (int j = 1; j < m; j++) {
        dp[0][j] = dp[0][j - 1] + abs(grid[0][j] - grid[0][j - 1]);
    }

    for (int i = 1; i < n; i++) {
        dp[i][0] = dp[i - 1][0] + abs(grid[i][0] - grid[i - 1][0]);
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            int cost_from_left =
                dp[i][j - 1] + abs(grid[i][j] - grid[i][j - 1]);
            int cost_from_up = dp[i - 1][j] + abs(grid[i][j] - grid[i - 1][j]);
            dp[i][j] = min(cost_from_left, cost_from_up);
        }
    }

    cout << dp[n - 1][m - 1] << endl;

    return 0;
}
