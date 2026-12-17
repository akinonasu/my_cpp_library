#include "algorithm/weighted_absolute_sums.hpp"
#include "geometry/chebyshev_manhattan_dist.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;

    // 斜めの 2 軸 u = i+j, v = i-j に人数を集計する。v は負になり得るので添字をずらす。
    std::vector<long> wu(2 * n - 1), wv(2 * n - 1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            auto [u, v] = chebyshev_to_manhattan_2x(i, j);
            long people = a[i] * b[j] % m;
            wu[u] += people;
            wv[v + n - 1] += people;
        }
    }

    // 変換後のマンハッタン距離は元のチェビシェフ距離の 2 倍。時間 O(N^2)、空間 O(N)。
    auto du = weighted_absolute_sums(wu);
    auto dv = weighted_absolute_sums(wv);
    long ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            auto [u, v] = chebyshev_to_manhattan_2x(i, j);
            long cost = (du[u] + dv[v + n - 1]) / 2;
            ans ^= cost + i * n + j;
        }
    }
    std::cout << ans << '\n';
}
