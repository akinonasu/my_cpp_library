#include "data_structure/add_clamp.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

#include "data_structure/segtree/segtree.hpp"

using F = monoid::AddClamp;

int main() {
    static_assert(!F::commutative);
    assert(F{}(LONG_MIN) == LONG_MIN && F::e()(LONG_MAX) == LONG_MAX);
    assert(F::add(5).then(F::chmax(3))(-10) == 3);
    assert(F::chmax(3).then(F::add(5))(-10) == 8);
    assert(F::chmax(3).then(F::chmin(-2))(LONG_MAX) == -2);
    assert(F::chmin(-2).then(F::chmax(3))(LONG_MIN) == 3);

    // long の両端も有限な制約。途中で long を超えた値を最後の操作で範囲内に戻す。
    auto up = F::add(LONG_MAX).then(F::add(LONG_MAX));
    auto down = F::add(LONG_MIN).then(F::add(LONG_MIN));
    assert(up.then(down)(2) == 0);
    assert(down.then(F::chmax(LONG_MIN))(0) == LONG_MIN);
    assert(up.then(F::chmin(LONG_MAX))(0) == LONG_MAX);
    assert(F::chmax(LONG_MAX).then(up).then(down)(LONG_MIN) == LONG_MAX - 2);
    assert(F::chmin(LONG_MIN).then(down).then(up).then(F::add(2))(LONG_MAX) == LONG_MIN);
    auto big = F::add(LONG_MIN);
    for (int i = 0; i < 59; ++i) big = big.then(big);
    assert(big.then(F::chmax(4))(LONG_MAX) == 4);

    // 非可換な区間積の順序、空区間、点更新、括弧の位置を変えた合成を逐次適用と照合。
    assert(MonoidSegTree<F>(0).all_prod()(8) == 8);
    std::mt19937 rng(467);
    for (int n = 1; n <= 35; ++n) {
        std::vector<int> type(n);
        std::vector<long> a(n);
        MonoidSegTree<F> seg(n);
        for (int step = 0; step < 500; ++step) {
            int i = rng() % n;
            type[i] = rng() % 4;
            a[i] = int(rng() % 41) - 20;
            F fs[] = {F::e(), F::add(a[i]), F::chmax(a[i]), F::chmin(a[i])};
            seg.set(i, fs[type[i]]);

            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            int p = l + rng() % (r - l + 1), q = p + rng() % (r - p + 1);
            auto f = seg.prod(l, p), g = seg.prod(p, q), h = seg.prod(q, r);
            for (long x : {-100L, 0L, 100L, long(rng() % 61) - 30}) {
                long y = x;
                for (int j = l; j < r; ++j) {
                    if (type[j] == 1) y += a[j];
                    if (type[j] == 2) y = std::max(y, a[j]);
                    if (type[j] == 3) y = std::min(y, a[j]);
                }
                assert(seg.prod(l, r)(x) == y);
                assert(F::op(F::op(f, g), h)(x) == y);
                assert(f.then(g.then(h))(x) == y);
            }
        }
    }

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    F{}.dump();
    F::chmin(-12).then(F::chmax(-50)).then(F::add(2)).dump();
    up.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "AddClamp(shift=0, lo=-inf, hi=inf)\n"
                        "AddClamp(shift=2, lo=-48, hi=-10)\n"
                        "AddClamp(shift=18446744073709551614, lo=-inf, hi=inf)\n");
#else
    assert(out.str().empty());
#endif
}
