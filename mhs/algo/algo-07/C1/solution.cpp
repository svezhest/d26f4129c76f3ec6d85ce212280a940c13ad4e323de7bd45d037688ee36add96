#include <iostream>
#include <unordered_map>

using namespace std;

unsigned int f(long long n, unordered_map<long long, unsigned int> &memo) {
    if (n <= 2) {
        return 1;
    }

    if (memo.find(n) != memo.end()) {
        return memo[n];
    }

    unsigned int result;
    if (n % 2 == 1) {
        result = f(n * 6 / 7, memo) + f(n * 2 / 3, memo);
    } else {
        result = f(n - 1, memo) + f(n - 3, memo);
    }

    memo[n] = result;
    return result;
}

int main() {
    long long n;
    cin >> n;

    unordered_map<long long, unsigned int> memo;
    cout << f(n, memo) << '\n';

    return 0;
}
