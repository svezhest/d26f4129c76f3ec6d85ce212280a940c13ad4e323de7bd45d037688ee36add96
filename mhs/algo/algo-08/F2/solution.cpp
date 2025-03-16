#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int MAXN = 105;

string s;
int n;
string dp[MAXN][MAXN];
string compress(const string &t) {
    if (t.empty())
        return "";
    if (t.size() == 1)
        return t;

    string best = t;
    int len = t.size();

    for (int period = 1; period <= len / 2; period++) {
        if (len % period != 0)
            continue;

        string pattern = t.substr(0, period);
        bool valid = true;
        for (int i = 0; i < len; i += period) {
            if (t.substr(i, period) != pattern) {
                valid = false;
                break;
            }
        }

        if (valid) {
            int repeats = len / period;
            string candidate =
                to_string(repeats) + "(" + dp[0][period - 1] + ")";
            candidate = to_string(repeats) + "(" + pattern + ")";
            if (candidate.size() < best.size()) {
                best = candidate;
            }
        }
    }

    return best;
}

string repeat_str(const string &s, int times) {
    string res;
    for (int i = 0; i < times; i++)
        res += s;
    return res;
}

bool is_repeat(const string &s, const string &pattern) {
    if (s.size() % pattern.size() != 0)
        return false;
    int k = s.size() / pattern.size();
    return repeat_str(pattern, k) == s;
}

int main() {
    cin >> s;
    n = s.size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = "";
        }
    }

    for (int i = 0; i < n; i++) {
        dp[i][i] = string(1, s[i]);
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            string original = s.substr(i, len);
            dp[i][j] = original;
            for (int k = i; k < j; k++) {
                string candidate = dp[i][k] + dp[k + 1][j];
                if (candidate.size() < dp[i][j].size()) {
                    dp[i][j] = candidate;
                }
            }

            for (int period = 1; period <= len / 2; period++) {
                if (len % period != 0)
                    continue;
                string pattern = s.substr(i, period);
                if (is_repeat(original, pattern)) {
                    int repeats = len / period;
                    string folded_pattern = dp[i][i + period - 1];
                    string candidate =
                        to_string(repeats) + "(" + folded_pattern + ")";
                    if (candidate.size() < dp[i][j].size()) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }
    }

    cout << dp[0][n - 1] << endl;

    return 0;
}
