#include "data_structure/min_plus_matrix.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

#include "data_structure/segtree/segtree.hpp"
#include "data_structure/swag.hpp"

int main() {
    using M = monoid::MinPlusMatrix<2>;
    static_assert(!M::commutative);
    M a, b;
    a[0][1] = -4;
    b[1][0] = 7;
    assert(M::op(a, b)[0][0] == 3 && M::op(b, a)[0][0] == M::inf);
    assert(M::op(a, M{}) == M{} && M::op(M{}, b) == M{});
    assert(a.apply({0, M::inf}) == M::Row({M::inf, -4}));
    assert(M::e().apply({LONG_MIN, LONG_MAX - 1}) == M::Row({LONG_MIN, LONG_MAX - 1}));

    using One = monoid::MinPlusMatrix<1>;
    One x, y;
    x[0][0] = LONG_MIN;
    y[0][0] = LONG_MAX - 1;
    assert(One::op(x, y)[0][0] == -2);

    MonoidSegTree<M> seg(std::vector<M>{a, b});
    assert(seg.prod(1, 1) == M::e() && seg.all_prod() == M::op(a, b));
    seg.set(0, M::e());
    assert(seg.all_prod() == b);
    MonoidAggregateDeque<M> q;
    assert(q.prod() == M::e());
    q.push_back(a);
    q.push_back(b);
    assert(q.prod() == M::op(a, b));
    q.pop_front();
    q.push_back(a);
    assert(q.prod() == M::op(b, a));

    // 3 段の全経路を列挙し、積の括弧の付け方・到達不能な状態も検証する。
    using T = monoid::MinPlusMatrix<3>;
    std::mt19937 rng(456);
    for (int rep = 0; rep < 2000; ++rep) {
        T p, r, s, want;
        for (T* part : {&p, &r, &s}) {
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (rng() % 2) (*part)[i][j] = int(rng() % 31) - 15;
                }
            }
        }
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                for (int u = 0; u < 3; ++u) {
                    for (int v = 0; v < 3; ++v) {
                        if (p[i][u] == T::inf || r[u][v] == T::inf || s[v][j] == T::inf) continue;
                        want[i][j] = std::min(want[i][j], p[i][u] + r[u][v] + s[v][j]);
                    }
                }
            }
        }
        assert(T::op(T::op(p, r), s) == want);
        assert(T::op(p, T::op(r, s)) == want);
        assert(T::op(T::e(), want) == want && T::op(want, T::e()) == want);
    }

    std::ostringstream out;
    auto* old = std::cerr.rdbuf(out.rdbuf());
    a.dump();
    q.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[inf -4; inf inf]\n[[inf inf; 7 inf] [inf -4; inf inf]]\n");
#else
    assert(out.str().empty());
#endif
}
