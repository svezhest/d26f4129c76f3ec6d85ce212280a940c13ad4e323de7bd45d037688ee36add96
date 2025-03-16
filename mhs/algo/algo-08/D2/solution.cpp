#include <algorithm>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

const int INF = 1e9;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N;
    std::cin >> N;

    std::vector<int> individual_prices(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> individual_prices[i];
    }

    int M;
    std::cin >> M;
    std::vector<std::pair<int, int>> bundles;
    for (int i = 0; i < M; ++i) {
        int price, k;
        std::cin >> price >> k;
        int mask = 0;
        for (int j = 0; j < k; ++j) {
            int cap_num;
            std::cin >> cap_num;
            mask |= (1 << (cap_num - 1));
        }
        bundles.push_back({price, mask});
    }

    int target_mask = 0;
    int cap_num;
    while (std::cin >> cap_num) {
        target_mask |= (1 << (cap_num - 1));
    }

    int dp_size = 1 << N;
    std::vector<int> dp(dp_size, INF);
    dp[0] = 0;
    for (int mask = 0; mask < dp_size; ++mask) {
        if (dp[mask] == INF) {
            continue;
        }

        for (int i = 0; i < N; ++i) {
            int new_mask = mask | (1 << i);
            if (new_mask != mask) {
                dp[new_mask] =
                    std::min(dp[new_mask], dp[mask] + individual_prices[i]);
            }
        }

        for (const auto &bundle : bundles) {
            int new_mask = mask | bundle.second;
            if (new_mask != mask) {
                dp[new_mask] = std::min(dp[new_mask], dp[mask] + bundle.first);
            }
        }
    }

    int min_cost = INF;
    for (int mask = 0; mask < dp_size; ++mask) {
        if ((mask & target_mask) == target_mask) {
            min_cost = std::min(min_cost, dp[mask]);
        }
    }

    std::cout << min_cost << "\n";

    return 0;
}
