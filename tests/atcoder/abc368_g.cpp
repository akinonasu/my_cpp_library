#include "data_structure/segtree/segtree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> a(n);
    std::vector<int> b(n);
    for (long& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    RangeSum<long> sum(a);
    RangeMax<int> mx(b);

    int q;
    std::cin >> q;
    while (q--) {
        int type;
        std::cin >> type;
        if (type != 3) {
            int i, x;
            std::cin >> i >> x;
            if (type == 1) sum.set(i - 1, x);
            else mx.set(i - 1, x);
            continue;
        }

        int l, r;
        std::cin >> l >> r;
        // 初手は必ず加算。以降 B[i] >= 2 の位置で v は少なくとも倍になるので、そのような位置は高々 59 個。
        long v = sum.get(l - 1);  // 残りは 0 始まりの [l, r)。
        while (l < r) {
            // B[i] = 1 の続く部分をまとめて加算し、次の 1 点だけで両方の候補を比べる。
            int i = std::min(r, mx.max_right(l, [](int x) { return x <= 1; }));
            v += sum.prod(l, i);
            if (i == r) break;
            // どちらを選んでも以後は減らないため、積も和も最終解の上限 10^18 以下。
            v = std::max(v + sum.get(i), v * mx.get(i));
            l = i + 1;
        }
        std::cout << v << '\n';
    }
}
