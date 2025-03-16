#include <iostream>
#include <climits>

using namespace std;

#define ll long long

static inline ll computeSurfaceArea(ll a, ll b, ll c) {
	return 2LL * (a * b + b * c + a * c);
}

static inline bool isLexicographicallySmaller(ll a, ll b, ll c,
		ll x, ll y, ll z) {
	if (a != x) return a < x;
	if (b != y) return b < y;
	return c < z;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	ll totalVolume;
	if (!(cin >> totalVolume)) return 0;

	ll optimalA = 1, optimalB = 1, optimalC = totalVolume;
	ll minimalSurfaceArea = computeSurfaceArea(optimalA, optimalB, optimalC);

	for (ll a = 1; a * a * a <= totalVolume; ++a) {
		if (totalVolume % a != 0) continue;

		ll leftover = totalVolume / a;
		for (ll b = a; b * b <= leftover; ++b) {
			if (leftover % b != 0) continue;

			ll c = leftover / b;
			ll surface = computeSurfaceArea(a, b, c);

			if (surface < minimalSurfaceArea ||
				(surface == minimalSurfaceArea &&
					isLexicographicallySmaller(a, b, c, optimalA, optimalB, optimalC))) {
				minimalSurfaceArea = surface;
				optimalA = a;
				optimalB = b;
				optimalC = c;
			}
		}
	}

	cout << optimalA << ' ' << optimalB << ' ' << optimalC << '\n';
	return 0;
}
