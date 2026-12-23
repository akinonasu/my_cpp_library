#include "algorithm/dynamic_subset_sum.hpp"
#include "graph/heavy_light_decomposition.hpp"
#include "math/modint.hpp"

#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<int> a(m);
    for (int& v : a) {
        std::cin >> v;
        --v;
    }
    HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        hld.add_edge(u - 1, v - 1);
    }
    hld.build();

    // 移動経路の辺を半開区間に分解する。差分の累積和が各辺の通過回数になる。
    std::vector<int> count(n + 1);
    for (int i = 1; i < m; ++i) {
        hld.path_query(a[i - 1], a[i], true, [&](int l, int r) {
            ++count[l];
            --count[r];
        });
    }
    count.resize(n);
    std::partial_sum(count.begin(), count.end(), count.begin());

    // R+B=total, R-B=K。K >= 0 なら青、K < 0 なら赤の通過回数の合計は (total-|K|)/2。
    int total = std::accumulate(count.begin(), count.end(), 0);
    int rest = total - std::abs(k);
    if (rest < 0 || rest % 2 != 0) {
        std::cout << 0 << '\n';
        return 0;
    }
    int target = rest / 2;
    DynamicSubsetSum<mint> dp(target);
    int unused = 0;
    for (int i = 1; i < n; ++i) {  // 根の位置 0 には対応する辺がない。
        if (count[i] == 0)
            ++unused;  // 一度も通らない辺はどちらの色でもよい。
        else
            dp.add(count[i]);
    }
    std::cout << dp.count(target) * mint(2).pow(unused) << '\n';
}
