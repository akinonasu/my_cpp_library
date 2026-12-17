#include "data_structure/segtree/applied_segtree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> p(n);
    RangeArgMin<int> mn(n);
    RangeArgMax<int> mx(n);
    // 値を入れ替えても、各葉に持たせる添字はその位置のまま。
    auto update = [&](int i) {
        mn.set(i, {p[i], i});
        mx.set(i, {p[i], i});
    };
    for (int i = 0; i < n; ++i) {
        std::cin >> p[i];
        update(i);
    }

    while (m--) {
        int l, r;
        std::cin >> l >> r;
        --l;  // 1 始まりの閉区間を 0 始まりの [l, r) にする。
        int i = mn.prod(l, r).idx;
        int j = mx.prod(l, r).idx;
        std::swap(p[i], p[j]);
        update(i);
        update(j);
    }
    for (int i = 0; i < n; ++i) std::cout << p[i] << (i + 1 == n ? '\n' : ' ');
}
