#include "algorithm/weighted_absolute_sums.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, d;
    std::cin >> n >> d;
    std::vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i];

    // 各軸で距離和が s になる整数座標の個数を求める。
    auto histogram = [&](const std::vector<int>& a) {
        auto [mn, mx] = std::minmax_element(a.begin(), a.end());
        // 入力範囲の外では、1 歩離れるごとに全 N 点との距離が増える。
        int lo = *mn - d / n, hi = *mx + d / n;
        std::vector<long> freq(hi - lo + 1);
        for (int v : a) ++freq[v - lo];

        std::vector<int> count(d + 1);
        for (long s : weighted_absolute_sums(freq)) {
            if (s <= d) ++count[s];
        }
        return count;
    };

    auto cx = histogram(x), cy = histogram(y);
    // x 方向に s を使うとき、y 方向には D-s 以下を使える。
    std::partial_sum(cy.begin(), cy.end(), cy.begin());
    long ans = 0;
    for (int s = 0; s <= d; ++s) ans += long(cx[s]) * cy[d - s];
    std::cout << ans << '\n';
}
