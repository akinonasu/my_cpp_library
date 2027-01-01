#include "algorithm/prefix_sums.hpp"
#include "data_structure/segtree/segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> delta(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        ++delta[a / 2 - 1];
        --delta[b / 2 - 1];
    }

    // 交差しない弦を括弧の開閉に変える。depth[k] は奇数頂点 2k+1 を囲む弦の数。
    auto depth = prefix_sums<int>(delta);
    RangeMin<int> seg(depth);
    int q;
    std::cin >> q;
    while (q--) {
        int c, d;
        std::cin >> c >> d;
        int l = c / 2, r = d / 2;
        // 両端を共通に囲む弦の数は、その間の深さの最小値。
        std::cout << depth[l] + depth[r] - 2 * seg.prod(l, r + 1) << '\n';
    }
}
