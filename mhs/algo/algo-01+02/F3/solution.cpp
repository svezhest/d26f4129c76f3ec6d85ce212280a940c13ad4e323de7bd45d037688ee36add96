#include <iostream>
#include <vector>
#include <deque>

using namespace std;

#define ll long long

struct Person {
	int desired;
	int arrivalTime;
	int index;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N;
	if (!(cin >> N)) return 0;

	vector<int> inventory(10001, 0);
	deque<Person> q;
	vector<ll> answers; answers.reserve(N);

	int type, T, A;
	for (int i = 0; i < N; ++i) {
		cin >> type >> T >> A;
		if (type == 1) {
			if (A >= 1 && A < static_cast<int>(inventory.size())) inventory[A] += 1;
			while (!q.empty()) {
				int want = q.front().desired;
				if (want >= 1 && want < static_cast<int>(inventory.size()) && inventory[want] > 0) {
					inventory[want] -= 1;
					ll waited = static_cast<ll>(T) - static_cast<ll>(q.front().arrivalTime);
					answers.push_back(waited);
					q.pop_front();
				} else break;
			}
		} else if (type == 2) {
			q.push_back(Person{A, T, static_cast<int>(answers.size())});
			while (!q.empty()) {
				int want = q.front().desired;
				if (want >= 1 && want < static_cast<int>(inventory.size()) && inventory[want] > 0) {
					inventory[want] -= 1;
					ll waited = static_cast<ll>(T) - static_cast<ll>(q.front().arrivalTime);
					answers.push_back(waited);
					q.pop_front();
				} else {
					break;
				}
			}
		}
	}

	while (!q.empty()) {
		answers.push_back(-1);
		q.pop_front();
	}

	for (size_t i = 0; i < answers.size(); ++i) {
		cout << answers[i] << (i + 1 == answers.size() ? '\n' : ' ');
	}
	return 0;
}
