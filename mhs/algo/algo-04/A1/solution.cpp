#include <iostream>
#include <set>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    multiset<int> data;

    for (int i = 0; i < n; ++i) {
        string operation;
        cin >> operation;

        if (operation == "GetMin") {
            cout << *data.begin() << '\n';
            data.erase(data.begin());
        } else if (operation == "GetMax") {
            cout << *data.rbegin() << '\n';
            data.erase(--data.end());
        } else if (operation.substr(0, 6) == "Insert") {
            int value = stoi(operation.substr(7, operation.length() - 8));
            data.insert(value);
        }
    }

    return 0;
}
