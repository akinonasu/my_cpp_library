#include "data_structure/segtree/persistent_segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;

    // 全行共通の列加算を差分配列で持つ。各行には最後の代入値と代入時の版を記録する。
    constexpr auto op = [](long a, long b) { return a + b; };
    constexpr auto e = [] { return 0L; };
    PersistentSegTree<long, op, e> diff(m + 1);
    int version = 0;
    std::vector<long> base(n);
    std::vector<int> assigned(n);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int l, r;
            long x;
            std::cin >> l >> r >> x;
            --l;
            version = diff.set(version, l, diff.get(version, l) + x);
            version = diff.set(version, r, diff.get(version, r) - x);
        } else if (type == 2) {
            int i;
            long x;
            std::cin >> i >> x;
            --i;
            base[i] = x;
            assigned[i] = version;
        } else {
            int i, j;
            std::cin >> i >> j;
            --i;
            // 1 始まりの j 列目への加算は [0, j) の和。代入より前の加算を差し引く。
            std::cout << base[i] + diff.prod(version, 0, j) - diff.prod(assigned[i], 0, j) << '\n';
        }
    }
}
