#include <algorithm>
#include <iostream>
#include <set>
#include <vector>
using namespace std;

const int MAXN = 100005;

vector<int> children[MAXN];
int n;

int grundy(int u) {
    if (children[u].empty()) {
        return 0;
    }

    vector<int> child_grundies;
    for (int v : children[u]) {
        child_grundies.push_back(grundy(v));
    }

    set<int> seen(child_grundies.begin(), child_grundies.end());
    int mex = 0;
    while (seen.find(mex) != seen.end()) {
        mex++;
    }
    return mex;
}

int main() {
    cin >> n;

    vector<int> parent(n + 1);
    int root = 0;

    for (int i = 1; i <= n; i++) {
        cin >> parent[i];
        if (parent[i] == 0) {
            root = i;
        } else {
            children[parent[i]].push_back(i);
        }
    }

    int result = grundy(root);
    cout << (result != 0 ? "YES" : "NO") << endl;

    return 0;
}
