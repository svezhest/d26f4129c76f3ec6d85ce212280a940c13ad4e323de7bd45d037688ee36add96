#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long n;
    cin >> n;

    vector<int> parts;
    int k = 1;

    while (n >= k) {
        parts.push_back(k);
        n -= k;
        k++;
    }

    if (n > 0) {
        parts.back() += n;
    }

    cout << parts.size() << endl;
    for (int i = 0; i < parts.size(); i++) {
        cout << parts[i];
        if (i < parts.size() - 1) cout << " ";
    }
    cout << endl;

    return 0;
}
