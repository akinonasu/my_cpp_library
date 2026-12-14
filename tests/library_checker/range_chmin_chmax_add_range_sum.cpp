#include "data_structure/segtree/segtree_beats.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    SegTreeBeats seg(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 3) {
            // 区間和の絶対値は最大 2×10^5 × 10^12 なので long に収まる。
            std::cout << long(seg.sum(l, r)) << '\n';
        } else {
            long b;
            std::cin >> b;
            if (t == 0)
                seg.chmin(l, r, b);
            else if (t == 1)
                seg.chmax(l, r, b);
            else
                seg.add(l, r, b);
        }
    }
}
