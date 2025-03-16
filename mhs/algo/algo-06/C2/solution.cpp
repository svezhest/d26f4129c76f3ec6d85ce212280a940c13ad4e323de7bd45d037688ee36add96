#include <iostream>
#include <vector>

using namespace std;

void dfs(int remaining, int maxPart, vector<int> &current) {
    if (remaining == 0) {
        for (int i = 0; i < current.size(); ++i) {
            if (i > 0)
                cout << " ";
            cout << current[i];
        }
        cout << endl;
        return;
    }

    for (int x = 1; x <= maxPart && x <= remaining; ++x) {
        current.push_back(x);
        dfs(remaining - x, x, current);
        current.pop_back();
    }
}

int main() {
    int N;
    cin >> N;

    vector<int> current;
    dfs(N, N, current);
    return 0;
}
