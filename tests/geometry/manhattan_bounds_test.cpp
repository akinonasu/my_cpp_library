#include "geometry/manhattan_bounds.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

#include "data_structure/segtree/segtree.hpp"

int main() {
    using M = monoid::ManhattanBounds;
    static_assert(M::commutative);
    M a(-2, 4), b(6, 1), c(0, 0);
    assert(M::e().empty() && M::op(M::e(), a) == a && M::op(a, M::e()) == a);
    assert(M::op(a, a) == a && M::op(a, b) == M::op(b, a));
    assert(M::op(M::op(a, b), c) == M::op(a, M::op(b, c)));
    assert(M::op(a, b).diameter() == 11 && a.diameter() == 0);

    // 答えが long に収まっても、x+y や x-y は範囲外になりうる。
    M p(LONG_MIN, LONG_MIN), q(LONG_MAX, LONG_MIN);
    assert(p.farthest(LONG_MIN, -1) == LONG_MAX);
    assert(M::op(q, {LONG_MAX, -1}).diameter() == LONG_MAX);
    assert(M::op(p, q) == M::op(q, p));

    // 点の置き換えを挟み、区間内の全点・全点対を走査した結果と比べる。
    using Point = std::pair<long, long>;
    std::mt19937 rng(437);
    auto coord = [&] { return long(rng() % 31) - 15; };
    auto dist = [](Point s, Point t) { return std::abs(s.first - t.first) + std::abs(s.second - t.second); };
    std::vector<Point> v(19);
    MonoidSegTree<M> seg(std::vector<M>(v.size(), c));
    for (int rep = 0; rep < 3000; ++rep) {
        int k = int(rng() % v.size());
        auto [x, y] = v[k] = {coord(), coord()};
        seg.set(k, {x, y});
        int l = int(rng() % (v.size() + 1)), r = int(rng() % (v.size() + 1));
        if (l > r) std::swap(l, r);
        M box = seg.prod(l, r);
        assert(box.empty() == (l == r));
        if (l == r) continue;
        Point t{coord(), coord()};
        long far = 0, diam = 0;
        for (int i = l; i < r; ++i) {
            far = std::max(far, dist(v[i], t));
            for (int j = l; j < i; ++j) diam = std::max(diam, dist(v[i], v[j]));
        }
        assert(box.farthest(t.first, t.second) == far && box.diameter() == diam);
    }

    std::ostringstream out;
    auto* old = std::cerr.rdbuf(out.rdbuf());
    M::e().dump();
    M::op(a, b).dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "ManhattanBounds(empty)\nManhattanBounds(u=[2, 7], v=[-6, 5])\n");
#else
    assert(out.str().empty());
#endif
}
