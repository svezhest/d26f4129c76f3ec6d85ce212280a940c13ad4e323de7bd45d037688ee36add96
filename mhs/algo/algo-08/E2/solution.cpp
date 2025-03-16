#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int MAXN = 105;

string s;
int n;
string dp[MAXN][MAXN];
bool matches(char a, char b) {
    return (a == '(' && b == ')') || (a == '[' && b == ']') ||
           (a == '{' && b == '}');
}

string concat(const string &a, const string &b) { return a + b; }

int main() {
    getline(cin, s);
    n = s.size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = "";
        }
    }

    for (int i = 0; i < n; i++) {
        dp[i][i] = "";
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;

            dp[i][j] = dp[i + 1][j];

            if (dp[i][j - 1].size() > dp[i][j].size()) {
                dp[i][j] = dp[i][j - 1];
            }

            if (matches(s[i], s[j])) {
                string candidate =
                    string(1, s[i]) + dp[i + 1][j - 1] + string(1, s[j]);
                if (candidate.size() > dp[i][j].size()) {
                    dp[i][j] = candidate;
                }
            }

            for (int k = i; k < j; k++) {
                string candidate = concat(dp[i][k], dp[k + 1][j]);
                if (candidate.size() > dp[i][j].size()) {
                    dp[i][j] = candidate;
                }
            }
        }
    }

    cout << dp[0][n - 1] << endl;

    return 0;
}
