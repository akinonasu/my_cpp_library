#include "data_structure/segtree/lazy_segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 加算の累積で 32 bit を超えるので、値も遅延加算量も long で持つ。
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    RangeAddMin<long> seg(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            long x;
            std::cin >> x;
            seg.apply(l, r, x);
        } else {
            std::cout << seg.prod(l, r) << '\n';
        }
    }
}
