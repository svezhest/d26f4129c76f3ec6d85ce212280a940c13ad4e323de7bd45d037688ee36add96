
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n))
        return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    sort(a.begin(), a.end());

    vector<long long> w(n - 1);
    for (int i = 0; i < n - 1; ++i)
        w[i] = a[i + 1] - a[i];

    const long long INF = (long long)4e18;
    vector<long long> dp0(n - 1, INF), dp1(n - 1, INF);

    dp1[0] = w[0];
    dp0[0] = INF;

    for (int i = 1; i < n - 1; ++i) {
        dp0[i] = dp1[i - 1];
        dp1[i] = w[i] + min(dp0[i - 1], dp1[i - 1]);
    }

    cout << dp1[n - 2] << '\n';
    return 0;
}
