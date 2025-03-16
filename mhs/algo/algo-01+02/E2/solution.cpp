#include <iostream>
#include <sstream>
#include <string>
#include <stack>

#define ll long long

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	string line;
	if (!getline(cin, line)) return 0;

	istringstream in(line);

	stack<ll> stack;
	string token;
	while (in >> token) {
		if (token == "+" || token == "-" || token == "*") {
			ll rhs = stack.top(); stack.pop();
			ll lhs = stack.top(); stack.pop();
			ll res = 0;
			if (token == "+") res = lhs + rhs;
			else if (token == "-") res = lhs - rhs;
			else res = lhs * rhs;
			stack.push(res);
		} else {
			ll val = token[0] - '0';
			stack.push(val);
		}
	}

	cout << stack.top() << '\n';
	return 0;
}
