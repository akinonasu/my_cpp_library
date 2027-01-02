#include "data_structure/segtree/dual_segtree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, int>>> by(m + 1);
    for (int i = 0; i < n; ++i) {
        int l, r;
        std::cin >> l >> r;
        by[r - l + 1].emplace_back(l, r + 1);
    }
    DualRangeAdd<int> short_cover(m + 1);
    int always = n;
    for (int d = 1; d <= m; ++d) {
        // 長さ d 以上の区間は必ず当たる。短い区間は複数の停車駅に当たらない。
        for (auto [l, r] : by[d - 1]) {
            short_cover.apply(l, r, 1);
            --always;
        }
        int ans = always;
        for (int x = d; x <= m; x += d) ans += short_cover.get(x);
        std::cout << ans << '\n';
    }
}
