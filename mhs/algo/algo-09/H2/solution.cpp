#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <vector>
#include <functional>
using namespace std;

struct Node {
    int freq;
    int ch;
    int left, right;
    Node() : freq(0), ch(-1), left(-1), right(-1) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    int freq[26] = {0};
    for (char c : s)
        ++freq[c - 'a'];

    vector<int> letters;
    for (int i = 0; i < 26; ++i)
        if (freq[i] > 0)
            letters.push_back(i);

    int k = (int)letters.size();

    vector<string> code(26);
    long long total_len = 0;

    if (k == 1) {
        int idx = letters[0];
        code[idx] = "0";
        total_len = (long long)freq[idx] * 1;
    } else {
        vector<Node> nodes;
        auto add_leaf = [&](int idx) {
            Node nd;
            nd.freq = freq[idx];
            nd.ch = idx;
            nodes.push_back(nd);
            return (int)nodes.size() - 1;
        };

        auto cmp = [&](int i, int j) { return nodes[i].freq > nodes[j].freq; };
        priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);

        for (int idx : letters)
            pq.push(add_leaf(idx));

        while (pq.size() > 1) {
            int a = pq.top();
            pq.pop();
            int b = pq.top();
            pq.pop();

            Node parent;
            parent.freq = nodes[a].freq + nodes[b].freq;
            parent.left = a;
            parent.right = b;
            nodes.push_back(parent);
            int pid = (int)nodes.size() - 1;
            pq.push(pid);
        }

        int root = pq.top();

        function<void(int, string)> dfs = [&](int v, const string &cur) {
            const Node &nd = nodes[v];
            if (nd.ch != -1) {
                code[nd.ch] = cur;
                return;
            }
            if (nd.left != -1)
                dfs(nd.left, cur + '0');
            if (nd.right != -1)
                dfs(nd.right, cur + '1');
        };
        dfs(root, "");

        for (int idx : letters)
            total_len += (long long)freq[idx] * (int)code[idx].size();
    }

    string encoded;
    encoded.reserve((size_t)total_len);
    for (char c : s)
        encoded += code[c - 'a'];

    cout << k << " " << total_len << "\n";
    for (int idx : letters)
        cout << char('a' + idx) << ": " << code[idx] << "\n";
    cout << encoded << "\n";

    return 0;
}
