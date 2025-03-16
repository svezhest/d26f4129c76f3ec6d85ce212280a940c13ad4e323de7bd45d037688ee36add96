#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

const long long INF = 9e18;

int N, K;
std::vector<int> a;
std::vector<long long> sum_mask;
std::vector<std::vector<int>> parent;
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cin >> N >> K;
    a.resize(N);
    long long total_sum = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
        total_sum += a[i];
    }

    sum_mask.resize(1 << N);
    for (int mask = 1; mask < (1 << N); ++mask) {
        int lsb = mask & -mask;
        int bit = __builtin_ctz(lsb);
        sum_mask[mask] = sum_mask[mask ^ lsb] + a[bit];
    }

    int K_eff = std::min(K, N);

    std::vector<std::vector<long long>> dp(K_eff + 1,
                                           std::vector<long long>(1 << N, INF));
    parent.assign(K_eff + 1, std::vector<int>(1 << N, -1));

    dp[0][0] = 0;

    for (int g = 1; g <= K_eff; ++g) {
        for (int mask = 1; mask < (1 << N); ++mask) {
            for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
                int prev_mask = mask ^ sub;
                if (dp[g - 1][prev_mask] != INF) {
                    long long cost =
                        dp[g - 1][prev_mask] + sum_mask[sub] * sum_mask[sub];
                    if (cost < dp[g][mask]) {
                        dp[g][mask] = cost;
                        parent[g][mask] = sub;
                    }
                }
            }
        }
    }

    long long min_sq_sum = INF;
    int g_opt = 0;
    int full_mask = (1 << N) - 1;
    for (int g = 1; g <= K_eff; ++g) {
        if (dp[g][full_mask] < min_sq_sum) {
            min_sq_sum = dp[g][full_mask];
            g_opt = g;
        }
    }

    std::vector<int> assignment(N);
    int mask = full_mask;
    int person_id = 1;
    while (g_opt > 0) {
        int sub = parent[g_opt][mask];
        int temp_sub = sub;
        while (temp_sub > 0) {
            int lsb = temp_sub & -temp_sub;
            int bit_idx = __builtin_ctz(lsb);
            assignment[bit_idx] = person_id;
            temp_sub ^= lsb;
        }
        person_id++;
        mask ^= sub;
        g_opt--;
    }

    double M = static_cast<double>(total_sum) / K;
    double sigma_sq = static_cast<double>(min_sq_sum) / K - M * M;
    if (sigma_sq < 0) {
        sigma_sq = 0;
    }
    double sigma = std::sqrt(sigma_sq);

    std::cout << std::fixed << std::setprecision(6) << sigma << "\n";
    for (int i = 0; i < N; ++i) {
        std::cout << assignment[i] << (i == N - 1 ? "" : " ");
    }
    std::cout << "\n";

    return 0;
}
