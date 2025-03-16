#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const double EPS = 1e-9;

struct Item {
    double weight;
    double cost;
    Item(double w, double c) : weight(w), cost(c) {}
};

double maxCost = 0.0;

double W;
vector<Item> items;

void dfs(int i, double currentWeight, double currentValue) {
    if (currentWeight > W + EPS)
        return;
    if (i == items.size()) {
        if (currentValue > maxCost + EPS) {
            maxCost = currentValue;
        }
        return;
    }

    dfs(i + 1, currentWeight, currentValue);

    dfs(i + 1, currentWeight + items[i].weight, currentValue + items[i].cost);
}

int main() {
    int n;
    cin >> n >> W;

    items.clear();
    for (int i = 0; i < n; ++i) {
        double w, c;
        cin >> w >> c;
        items.emplace_back(w, c);
    }

    maxCost = 0.0;
    dfs(0, 0.0, 0.0);

    cout << fixed << setprecision(9) << maxCost << endl;

    return 0;
}
