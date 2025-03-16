#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string s;
    cin >> s;

    int L = -1;
    int R = n;

    while (L + 1 < R) {
        int M = (L + R) / 2;
        if (s[M] == '0') {
            L = M;
        } else {
            R = M;
        }
    }

    cout << L << ' ' << R << '\n';

    return 0;
}
