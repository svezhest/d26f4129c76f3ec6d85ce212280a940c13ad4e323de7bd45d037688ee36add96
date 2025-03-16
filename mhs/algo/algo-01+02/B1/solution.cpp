#include <iostream>
#include <climits>

using namespace std;

#define ll long long

static inline ll computeSurfaceArea(ll a, ll b, ll c) {
	return 2LL * (a * b + b * c + a * c);
}

static inline bool isLexSmaller(ll a, ll b, ll c,
		ll x, ll y, ll z) {
	if (a != x) return a < x;
	if (b != y) return b < y;
	return c < z;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	ll n;
	if (!(cin >> n)) {
		return 0;
	}

	ll bestA = 1, bestB = 1, bestC = n;
	ll bestSurface = computeSurfaceArea(bestA, bestB, bestC);

	for (ll a = 1; a * a * a <= n; ++a) {
		if (n % a != 0) {
			continue;
		}
		ll m = n / a;
		for (ll b = a; b * b <= m; ++b) {
			if (m % b != 0) {
				continue;
			}
			ll c = m / b;
			ll surface = computeSurfaceArea(a, b, c);
			if (surface < bestSurface || (surface == bestSurface && isLexSmaller(a, b, c, bestA, bestB, bestC))) {
				bestSurface = surface;
				bestA = a; bestB = b; bestC = c;
			}
		}
	}

	cout << bestSurface << ' ' << bestA << ' ' << bestB << ' ' << bestC << '\n';
	return 0;
}
