#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    vector<pair<int, int>> swaps;

    auto heapifyDown = [&](int i) {
        while (2 * i <= n) {
            int left = 2 * i;
            int right = 2 * i + 1;
            int smallest = i;

            if (left <= n && a[left] < a[smallest]) {
                smallest = left;
            }
            if (right <= n && a[right] < a[smallest]) {
                smallest = right;
            }

            if (smallest != i) {
                swap(a[i], a[smallest]);
                swaps.push_back({i, smallest});
                i = smallest;
            } else {
                break;
            }
        }
    };

    for (int i = n / 2; i >= 1; --i) {
        heapifyDown(i);
    }

    cout << swaps.size() << '\n';
    for (const auto &s : swaps) {
        cout << s.first << ' ' << s.second << '\n';
    }

    return 0;
}