#include <iostream>
#include <vector>

using namespace std;

int quickSortDepth(vector<int> arr, int depth = 0) {
    if (arr.size() <= 1) {
        return depth;
    }

    int pivot_idx = (arr.size() - 1) / 2;
    int pivot = arr[pivot_idx];

    vector<int> less, greater;

    for (int x : arr) {
        if (x < pivot) {
            less.push_back(x);
        } else if (x > pivot) {
            greater.push_back(x);
        }
    }

    int max_depth = depth;

    max_depth = max(max_depth, quickSortDepth(less, depth));
    max_depth = max(max_depth, quickSortDepth(greater, depth));

    return max_depth + 1;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << quickSortDepth(arr) << endl;

    return 0;
}