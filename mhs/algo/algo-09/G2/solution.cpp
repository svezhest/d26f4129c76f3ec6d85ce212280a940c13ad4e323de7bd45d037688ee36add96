#include <iostream>
#include <vector>
#include <sstream>
using namespace std;

struct Node {
    int nxt[2];
    char ch;
    Node() {
        nxt[0] = nxt[1] = -1;
        ch = 0;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, l;
    if (!(cin >> k >> l)) {
        return 0;
    }
    cin.ignore();
    vector<Node> trie(1);
    for (int i = 0; i < k; ++i) {
        string line;
        getline(cin, line);
        istringstream iss(line);
        char letter, colon;
        string code;
        iss >> letter >> colon >> code;
        int v = 0;
        for (char bit : code) {
            int b = bit - '0';
            if (trie[v].nxt[b] == -1) {
                trie[v].nxt[b] = (int)trie.size();
                trie.emplace_back();
            }
            v = trie[v].nxt[b];
        }
        trie[v].ch = letter;
    }

    string encoded;
    getline(cin, encoded);

    string answer;
    answer.reserve(100000);
    int v = 0;
    for (char bit : encoded) {
        int b = bit - '0';
        v = trie[v].nxt[b];
        if (trie[v].ch != 0) {
            answer.push_back(trie[v].ch);
            v = 0;
        }
    }

    cout << answer << '\n';
    return 0;
}
