#include <iostream>
#include <vector>
#include <deque>

#define ll long long

using namespace std;

static void computeRowWindowMinima(
	const vector<vector<ll>> &matrix,
	int windowSize,
	vector<vector<ll>> &rowMinima
) {
	const int n = static_cast<int>(matrix.size());
	const int outWidth = n - windowSize + 1;
	rowMinima.assign(n, vector<ll>(outWidth));

	for (int row = 0; row < n; ++row) {
		deque<int> increasingDeque;
		for (int col = 0; col < n; ++col) {
			while (!increasingDeque.empty() && matrix[row][increasingDeque.back()] >= matrix[row][col]) {
				increasingDeque.pop_back();
			}
			increasingDeque.push_back(col);

			if (increasingDeque.front() <= col - windowSize) {
				increasingDeque.pop_front();
			}

			if (col >= windowSize - 1) {
				const int startCol = col - (windowSize - 1);
				rowMinima[row][startCol] = matrix[row][increasingDeque.front()];
			}
		}
	}
}

static void computeColumnWindowMinima(
	const vector<vector<ll>> &rowMinima,
	int windowSize,
	vector<vector<ll>> &result
) {
	const int n = static_cast<int>(rowMinima.size());
	const int outWidth = static_cast<int>(rowMinima[0].size());
	const int outHeight = n - windowSize + 1;
	result.assign(outHeight, vector<ll>(outWidth));

	for (int col = 0; col < outWidth; ++col) {
		deque<int> increasingDeque;
		for (int row = 0; row < n; ++row) {
			while (!increasingDeque.empty() && rowMinima[increasingDeque.back()][col] >= rowMinima[row][col]) {
				increasingDeque.pop_back();
			}
			increasingDeque.push_back(row);

			if (increasingDeque.front() <= row - windowSize) {
				increasingDeque.pop_front();
			}

			if (row >= windowSize - 1) {
				const int startRow = row - (windowSize - 1);
				result[startRow][col] = rowMinima[increasingDeque.front()][col];
			}
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, L;
	if (!(cin >> n >> L)) return 0;

	vector<vector<ll>> matrix(n, vector<ll>(n));
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			cin >> matrix[i][j];
		}
	}

	const int outSize = n - L + 1;

	vector<vector<ll>> rowMinima;
	vector<vector<ll>> answer;

	computeRowWindowMinima(matrix, L, rowMinima);
	computeColumnWindowMinima(rowMinima, L, answer);

	for (int i = 0; i < outSize; ++i) {
		for (int j = 0; j < outSize; ++j) {
			if (j) cout << ' ';
			cout << answer[i][j];
		}
		cout << '\n';
	}
	return 0;
}
