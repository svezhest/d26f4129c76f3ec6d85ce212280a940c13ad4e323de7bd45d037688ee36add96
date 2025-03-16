#include <iostream>
#include <string>

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	string s;
	if (!getline(cin, s)) return 0;

	string out;
	out.reserve(s.size());
	bool inWord = false;
	for (size_t i = 0; i < s.size(); ++i) {
		char ch = s[i];
		if (ch == ' ') {
			if (!out.empty() && inWord) {
				out.push_back(' ');
				inWord = false;
			}
		} else {
			out.push_back(ch);
			inWord = true;
		}
	}
	if (!out.empty() && out.back() == ' ') out.pop_back();

	cout << out << '\n';
	return 0;
}
