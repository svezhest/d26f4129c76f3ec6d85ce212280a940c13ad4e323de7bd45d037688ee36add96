#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> count(101, 0);

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;

        int pos = 0;
        for (int j = 1; j <= x; ++j) {
            pos += count[j];
        }

        if (i > 0) {
            cout << " ";
        }
        cout << pos;

        count[x]++;
    }
    cout << endl;

    return 0;
}
