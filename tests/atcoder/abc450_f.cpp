#include "data_structure/segtree/lazy_segtree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> to(n);
    while (m--) {
        int x, y;
        std::cin >> x >> y;
        to[x - 1].push_back(y - 1);
    }

    // 後ろ向きの辺があるので、頂点 0 から届く範囲は [0, r]。右端 r ごとに通り数を持つ。
    RangeAffineSum<mint> dp(n);
    dp.set(0, {1, 1});
    for (int x = 0; x < n; ++x) {
        // r < x なら以後どの辺でも範囲を伸ばせないので更新不要。
        for (int y : to[x]) {
            // x <= r < y なら辺を残すと y に進む。r >= y なら残しても消しても r のまま。
            mint ways = dp.prod(x, y).sum;
            dp.apply(y, n, {2, 0});
            dp.apply(y, {1, ways});
        }
    }
    std::cout << dp.get(n - 1).sum << '\n';
}
