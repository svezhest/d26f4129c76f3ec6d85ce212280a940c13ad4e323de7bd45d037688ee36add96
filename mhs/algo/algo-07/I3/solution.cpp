#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <utility>
#include <cstdio>
#include <cstdint>
#include <numeric>

using namespace std;

using ull = unsigned long long;
using i128 = __int128_t;

inline ull subCost(ull d, ull C) { return d / C + d % C; }

void solve_one(ull n, ull A, ull B, ull C) {
    if (n == 1) {
        printf("1 1\n");
        return;
    }

    unordered_map<ull, ull> dist;
    unordered_map<ull, pair<ull, char>> parent;

    dist.reserve(50000);
    parent.reserve(50000);

    priority_queue<pair<ull, ull>, vector<pair<ull, ull>>,
                   greater<pair<ull, ull>>>
        pq;
    dist[n] = 0;
    pq.push({0, n});

    while (!pq.empty()) {
        auto [d, x] = pq.top();
        pq.pop();
        if (d != dist[x])
            continue;
        if (x == 1)
            break;

        {
            ull cost = subCost(x - 1, C);
            ull nd = d + cost;
            if (!dist.count(1) || nd < dist[1]) {
                dist[1] = nd;
                parent[1] = {x, 'S'};
                pq.push({nd, 1});
            }
        }

        if (x > 1) {
            ull nd = d + 1;
            if (!dist.count(x - 1) || nd < dist[x - 1]) {
                dist[x - 1] = nd;
                parent[x - 1] = {x, '1'};
                pq.push({nd, x - 1});
            }
        }
        if (x > C) {
            ull nd = d + 1;
            if (!dist.count(x - C) || nd < dist[x - C]) {
                dist[x - C] = nd;
                parent[x - C] = {x, 'C'};
                pq.push({nd, x - C});
            }
        }

        for (char op : {'A', 'B'}) {
            ull M = (op == 'A') ? A : B;
            ull base = x / M;
            ull r = x % M;

            vector<ull> ks_to_check;
            ks_to_check.push_back(0);

            if (C > 0) {
                ull g = std::gcd(M, C);
                if (r % g == 0) {
                    ull C_g = C / g;
                    ull M_g = M / g;
                    ull r_g = r / g;

                    long long inv_M_g = -1;
                    for (long long i = 1; i < C_g; ++i) {
                        if ((M_g * i) % C_g == 1) {
                            inv_M_g = i;
                            break;
                        }
                    }

                    if (inv_M_g != -1) {
                        long long k_mod =
                            (-(long long)r_g * inv_M_g) % (long long)C_g;
                        if (k_mod < 0)
                            k_mod += C_g;
                        ks_to_check.push_back(k_mod);
                    }
                }
            }

            sort(ks_to_check.begin(), ks_to_check.end());
            ks_to_check.erase(unique(ks_to_check.begin(), ks_to_check.end()),
                              ks_to_check.end());

            for (ull k : ks_to_check) {
                if (base < k + 1)
                    continue;
                ull y = base - k;
                ull dsub = r + k * M;
                ull cost = subCost(dsub, C) + 1;
                ull nd = d + cost;
                if (!dist.count(y) || nd < dist[y]) {
                    dist[y] = nd;
                    parent[y] = {x, op};
                    pq.push({nd, y});
                }
            }
        }
    }

    vector<ull> seq;
    seq.push_back(1);
    ull cur = 1;
    while (cur != n) {
        auto [prev, op] = parent[cur];
        if (op == 'S') {
            ull diff = prev - cur;
            ull cntC = diff / C;
            ull cnt1 = diff % C;
            for (ull i = 0; i < cntC; ++i)
                seq.push_back(seq.back() + C);
            for (ull i = 0; i < cnt1; ++i)
                seq.push_back(seq.back() + 1);
        } else if (op == '1') {
            seq.push_back(seq.back() + 1);
        } else if (op == 'C') {
            seq.push_back(seq.back() + C);
        } else {
            ull M = (op == 'A') ? A : B;
            i128 mul = (i128)cur * M;
            seq.push_back((ull)mul);
            ull d = prev - (ull)mul;
            ull cntC = d / C;
            ull cnt1 = d % C;
            for (ull i = 0; i < cntC; ++i)
                seq.push_back(seq.back() + C);
            for (ull i = 0; i < cnt1; ++i)
                seq.push_back(seq.back() + 1);
        }
        cur = prev;
    }

    printf("%llu", (unsigned long long)seq.size());
    for (ull v : seq)
        printf(" %llu", v);
    printf("\n");
}

int main() {
    ull n, A, B, C;
    while (scanf("%llu %llu %llu %llu", &n, &A, &B, &C) == 4) {
        solve_one(n, A, B, C);
    }
    return 0;
}
