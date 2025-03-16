#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;

    vector<pair<int, int>> distances;
    vector<pair<int, int>> rates;
    for (int i = 0; i < N; ++i) {
        int d;
        cin >> d;
        distances.emplace_back(d, i);
    }

    for (int i = 0; i < N; ++i) {
        int r;
        cin >> r;
        rates.emplace_back(r, i);
    }

    sort(distances.begin(), distances.end(), greater<pair<int, int>>());
    sort(rates.begin(), rates.end());

    vector<int> assignment(N);
    for (int i = 0; i < N; ++i) {
        int employee_idx = distances[i].second;
        int taxi_idx = rates[i].second;
        assignment[employee_idx] = taxi_idx;
    }

    for (int i = 0; i < N; ++i) {
        if (i > 0)
            cout << " ";
        cout << assignment[i] + 1;
    }
    cout << endl;

    return 0;
}
