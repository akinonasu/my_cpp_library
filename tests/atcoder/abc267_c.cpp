#include "data_structure/segtree/index_sum.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;

    // どの区間でも左端の重みは 1。全ての候補が負の場合に備え、最初の区間で初期化する。
    RangeIndexSum<long> seg(a);
    long ans = seg.prod_relative_weighted_sum(0, m);
    for (int l = 1; l + m <= n; ++l) {
        ans = std::max(ans, seg.prod_relative_weighted_sum(l, l + m));
    }
    std::cout << ans << '\n';
}
