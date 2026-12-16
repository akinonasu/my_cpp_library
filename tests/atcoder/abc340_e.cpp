#include "data_structure/segtree/dual_segtree.hpp"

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

    // 値への作用も、区間に重なった作用の合成も加算。
    auto add = [](long x, long y) { return x + y; };
    auto id = [] { return 0L; };
    DualSegTree<long, long, add, add, id> boxes(a);
    while (m--) {
        int p;
        std::cin >> p;
        long balls = boxes.get(p);
        boxes.set(p, 0);

        // 何周分かを全体に配り、余りは次の箱から末尾で折り返して配る。
        boxes.apply(0, n, balls / n);
        int end = p + 1 + int(balls % n);
        boxes.apply(p + 1, std::min(end, n), 1);
        if (end > n) boxes.apply(0, end - n, 1);
    }
    for (int i = 0; i < n; ++i) std::cout << boxes.get(i) << (i + 1 == n ? '\n' : ' ');
}
