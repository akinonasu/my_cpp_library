#include "data_structure/segtree/sparse_segtree.hpp"

#include <iostream>
#include <utility>

struct PositionSum {
    long odd, even;
    int size;
};

PositionSum op(PositionSum l, PositionSum r) {
    // 昇順の列を連結すると、左が奇数個のときだけ右の奇数番目と偶数番目が入れ替わる。
    if (l.size % 2) std::swap(r.odd, r.even);
    return {l.odd + r.odd, l.even + r.even, l.size + r.size};
}

PositionSum e() { return {}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    // 直前の答えで次の値が決まるので、座標圧縮せず、出現した値だけに節点を作る。
    constexpr long mod = 1'000'000'000;
    SparseSegTree<PositionSum, op, e> seg(1, mod + 1);
    long ans = 0;
    while (q--) {
        long y;
        std::cin >> y;
        long x = (y + ans) % mod + 1;
        seg.set(x, op(seg.get(x), {x, 0, 1}));
        ans = seg.all_prod().odd;
        std::cout << ans << '\n';
    }
}
