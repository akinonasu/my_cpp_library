#include "data_structure/segtree/lazy_segtree.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

struct Plates {
    long max_up;  // 表向きの皿にある個数の最大値。表向きがなければ -1。
    bool has_down;
};

struct Action {
    int flips;
    long add;  // 最後の反転より後の加算だけが残る。
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    auto op = [](Plates a, Plates b) {
        return Plates{std::max(a.max_up, b.max_up), a.has_down || b.has_down};
    };
    auto e = [] { return Plates{-1, false}; };
    auto leaf = [] { return Plates{0, false}; };
    auto mapping = [](Action f, Plates a) {
        if (f.flips > 0) {
            // 偶数回の反転でも、向きは戻るが元のたこ焼きは残らない。
            bool has_up = a.max_up >= 0;
            if (f.flips % 2 == 1) std::swap(has_up, a.has_down);
            a.max_up = has_up ? 0 : -1;
        }
        if (a.max_up >= 0) a.max_up += f.add;
        return a;
    };
    auto composition = [](Action f, Action g) {
        // g の後に f を行う。f が反転を含むなら g の加算分は消える。
        return Action{f.flips + g.flips, f.flips > 0 ? f.add : g.add + f.add};
    };
    auto id = [] { return Action{0, 0}; };
    LazySegTree<Plates, op, e, Action, mapping, composition, id, leaf> plates(n);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        --l;
        if (type == 1) {
            long x;
            std::cin >> x;
            plates.apply(l, r, {0, x});
        } else if (type == 2) {
            plates.apply(l, r, {1, 0});
        } else {
            std::cout << std::max(0L, plates.prod(l, r).max_up) << '\n';
        }
    }
}
