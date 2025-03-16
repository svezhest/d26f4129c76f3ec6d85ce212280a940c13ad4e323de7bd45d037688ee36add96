#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<string> pieces;
    string s;
    while (cin >> s) {
        pieces.push_back(s);
    }

    sort(pieces.begin(), pieces.end(),
         [](const string &a, const string &b) { return a + b > b + a; });

    for (int i = 0; i < pieces.size(); ++i) {
        cout << pieces[i];
    }
    cout << endl;

    return 0;
}
