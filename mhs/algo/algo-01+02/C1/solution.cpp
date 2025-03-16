#include <iostream>
#include <climits>

#define ll long long
#define ull unsigned long long

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int numRectangles;
	if (!(cin >> numRectangles)) return 0;

	ll left, bottom, right, top;
	cin >> left >> bottom >> right >> top;

	for (int i = 1; i < numRectangles; ++i) {
		ll x1, y1, x2, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		if (x1 > left) left = x1;
		if (y1 > bottom) bottom = y1;
		if (x2 < right) right = x2;
		if (y2 < top) top = y2;
	}

	ll width = right - left;
	ll height = top - bottom;
	if (width < 0) width = 0;
	if (height < 0) height = 0;
	ull area = static_cast<ull>(width) * static_cast<ull>(height);
	cout << area << '\n';
	return 0;
}
