#include "algorithm/previous_greater_indices.hpp"
#include "data_structure/segtree/lazy_segtree.hpp"

#include <iostream>
#include <vector>

long solve(const std::vector<int>& a) {
    int n = int(a.size());
    auto neg = a;
    for (int& x : neg) x = -x;
    auto prev_max = previous_greater_indices(a);
    auto prev_min = previous_greater_indices(neg);
    RangeAddMin<long> seg(n);
    long dp = 0;
    for (int r = 0; r < n; ++r) {
        // seg[l] は l 個目までの最小費用 + A[l..r] の最大値と最小値の差。
        // 右端を追加すると極値が変わる開始位置は、直前の大きい/小さい要素で区切られる。
        for (int j = r - 1; j != prev_max[r]; j = prev_max[j]) {
            seg.apply(prev_max[j] + 1, j + 1, a[r] - a[j]);
        }
        for (int j = r - 1; j != prev_min[r]; j = prev_min[j]) {
            seg.apply(prev_min[j] + 1, j + 1, a[j] - a[r]);
        }
        seg.set(r, dp);
        dp = seg.prod(0, r);  // 長さ 1 の区間を除外する。各要素を辿る回数は最大・最小それぞれ高々 1 回。
    }
    return dp;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::cout << solve(a) << '\n';
    return 0;
}
