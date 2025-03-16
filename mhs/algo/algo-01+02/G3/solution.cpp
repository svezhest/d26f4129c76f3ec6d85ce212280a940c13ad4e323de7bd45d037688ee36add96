#include <iostream>
#include <vector>
#include <cstdint>

#define ll long long
#define ull unsigned long long

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n; ll k;
	
	if (!(cin >> n >> k)) {
		return 0;
	}
	
	const uint32_t MASK = (1u << 30) - 1u;

	vector<uint32_t> a(n);
	for (int i = 0; i < n; ++i) {
		ull value;
		cin >> value;
		a[i] = static_cast<uint32_t>(value) & MASK;
	}

	int head = 0;
	int tail = n - 1;
	for (ll step = 0; step < k; ++step) {
		uint32_t x = a[head];
		uint32_t y = a[tail];
		if (x < y) {
			head += 1;
			if (head == n) {
				head = 0;
			}
			tail += 1;
			if (tail == n) {
				tail = 0;
			}
			a[tail] = (x + y) & MASK;
		} else {
			tail -= 1;
			if (tail < 0) {
				tail += n;
			}
			head -= 1;
			if (head < 0) {
				head += n;
			}
			a[head] = (y - x) & MASK;
		}
	}

	for (int i = 0; i < n; ++i) {
		int idx = head + i; if (idx >= n) idx -= n;
		cout << a[idx] << (i + 1 == n ? '\n' : ' ');
	}
	return 0;
}
