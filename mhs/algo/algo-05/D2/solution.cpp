#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Gem {
    int value, weight, index;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int numGems, selectCount;
    cin >> numGems >> selectCount;

    vector<Gem> gems(numGems);
    for (int i = 0; i < numGems; ++i) {
        cin >> gems[i].value >> gems[i].weight;
        gems[i].index = i + 1;
    }

    double low = 0.0, high = 1e8;
    vector<pair<double, int>> differences(numGems);

    for (int iter = 0; iter < 100; ++iter) {
        double mid = (low + high) / 2.0;

        for (int i = 0; i < numGems; ++i) {
            differences[i].first = gems[i].value - mid * gems[i].weight;
            differences[i].second = gems[i].index;
        }

        nth_element(differences.begin(), differences.begin() + selectCount,
                    differences.end(),
                    [](const auto &a, const auto &b) { return a.first > b.first; });
        
        double totalDifference = 0;
        for (int i = 0; i < selectCount; ++i) {
            totalDifference += differences[i].first;
        }

        if (totalDifference >= 0) {
            low = mid;
        } else {
            high = mid;
        }
    }

    vector<int> selectedIndices(selectCount);
    for (int i = 0; i < selectCount; ++i) {
        selectedIndices[i] = differences[i].second;
    }

    sort(selectedIndices.begin(), selectedIndices.end());    
    for (int i = 0; i < selectCount; ++i) {
        if (i > 0) cout << " ";
        cout << selectedIndices[i];
    }
    cout << endl;

    return 0;
}
