#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int comparisons = 0;

    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (a[j] <= key) {
                break;
            }
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }

    cout << comparisons << '\n';
    return 0;
}
