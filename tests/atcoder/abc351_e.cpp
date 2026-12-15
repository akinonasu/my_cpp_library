#include "geometry/chebyshev_manhattan_dist.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

long pair_distance_sum(std::vector<long>& a) {
    std::sort(a.begin(), a.end());
    long ans = 0, sum = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        // 左側の i 点との距離をまとめて加える。
        ans += a[i] * i - sum;
        sum += a[i];
    }
    return ans;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::array<std::vector<long>, 2> us, vs;
    for (int i = 0; i < n; ++i) {
        long x, y;
        std::cin >> x >> y;
        // (u, v) = (x + y, x - y) では、1 回のジャンプで片方だけが ±2 変わる。
        auto [u, v] = chebyshev_to_manhattan_2x(x, y);
        int parity = int(u % 2);
        us[parity].push_back(u);
        vs[parity].push_back(v);
    }

    // x + y の偶奇が一致する点同士だけが行き来でき、必要な回数はマンハッタン距離の半分。
    long ans = 0;
    for (int p = 0; p < 2; ++p) {
        ans += (pair_distance_sum(us[p]) + pair_distance_sum(vs[p])) / 2;
    }
    std::cout << ans << '\n';
}
