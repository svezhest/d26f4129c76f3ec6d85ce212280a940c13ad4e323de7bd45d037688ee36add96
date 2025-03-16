#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAX_N = 50000;
vector<int> dp(MAX_N + 1, 1000000); 

void precompute() {
    dp[0] = 0;
    for (int i = 1; i <= MAX_N; i++) {
        for (int j = 1; j * j * j <= i; j++) {
            dp[i] = min(dp[i], dp[i - j * j * j] + 1);
        }
    }
}

int main() {
    precompute();

    int n;
    while (cin >> n) {
        cout << dp[n] << endl;
    }

    return 0;
}
