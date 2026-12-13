#include "algorithm/dp/slope_trick.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <random>
#include <utility>

int main() {
    SlopeTrick f;
    assert(f.min() == 0 && f.get(LONG_MIN) == 0 && f.get(LONG_MAX) == 0);
    assert(f.argmin() == std::make_pair(LONG_MIN, LONG_MAX));
    f.add_abs(3);
    f.shift(-1, 2);
    f.add_const(-7);
    f.dump();
    assert(f.argmin() == std::make_pair(2L, 5L));
    assert(f.min() == -7 && f.get(0) == -5 && f.get(6) == -6);
    f.prefix_min();
    assert(f.argmin() == std::make_pair(2L, LONG_MAX));
    f.suffix_min();
    assert(f.min() == -7 && f.get(LONG_MAX) == -7 && f.get(LONG_MIN) == -7);

    // 64 bit を超える座標差・内部オフセット・一時的な最小値。
    SlopeTrick g;
    g.add_const(LONG_MIN);
    g.add_abs(LONG_MIN);
    assert(g.get(LONG_MAX) == LONG_MAX);
    g.add_abs(LONG_MAX);
    assert(g.min() == LONG_MAX && g.get(0) == LONG_MAX);
    assert(g.argmin() == std::make_pair(LONG_MIN, LONG_MAX));
    g.add_const(5);
    g.add_const(-10);
    assert(g.min() == LONG_MAX - 5);
    SlopeTrick h;
    h.shift(LONG_MAX);
    h.shift(LONG_MAX);
    h.add_abs(LONG_MIN);
    h.shift(LONG_MAX);
    assert(h.argmin() == std::make_pair(-1L, -1L));
    assert(h.get(0) == 1);

    // 有効な区間を shift のたびに狭める。全折れ点は |x| <= 8 + 24 * 4 の範囲に残る。
    std::mt19937 rng(31023);
    constexpr int m = 240;
    for (int trial = 0; trial < 1000; ++trial) {
        SlopeTrick s;
        std::array<long, 2 * m + 1> v{};
        int bound = m;
        for (int step = 0; step < 24; ++step) {
            int op = int(rng() % 8);
            int a = int(rng() % 17) - 8;
            if (op <= 3) {
                if (op == 0) s.add_const(a);
                if (op == 1) s.add_abs(a);
                if (op == 2) s.add_a_minus_x(a);
                if (op == 3) s.add_x_minus_a(a);
                for (int x = -bound; x <= bound; ++x) {
                    if (op == 0) v[m+x] += a;
                    if (op == 1) v[m+x] += std::abs(x - a);
                    if (op == 2) v[m+x] += std::max(0, a - x);
                    if (op == 3) v[m+x] += std::max(0, x - a);
                }
            } else if (op == 4) {
                s.prefix_min();
                for (int i = m-bound+1; i <= m+bound; ++i) v[i] = std::min(v[i], v[i-1]);
            } else if (op == 5) {
                s.suffix_min();
                for (int i = m+bound-1; i >= m-bound; --i) v[i] = std::min(v[i], v[i+1]);
            } else {
                int lo = int(rng() % 9) - 4;
                int hi = op == 6 ? lo : int(rng() % 9) - 4;
                if (lo > hi) std::swap(lo, hi);
                if (op == 6) s.shift(lo);
                else s.shift(lo, hi);
                auto old = v;
                bound -= 4;
                for (int x = -bound; x <= bound; ++x) {
                    v[m+x] = *std::min_element(old.begin()+m+x-hi, old.begin()+m+x-lo+1);
                }
            }
            auto first = v.begin() + m - bound, last = v.begin() + m + bound + 1;
            long best = *std::min_element(first, last);
            int lo = -bound, hi = bound;
            while (v[m+lo] != best) ++lo;
            while (v[m+hi] != best) --hi;
            assert(s.min() == best);
            assert(s.argmin() == std::make_pair(lo == -bound ? LONG_MIN : lo,
                                                hi == bound ? LONG_MAX : hi));
            for (int x = -bound; x <= bound; ++x) assert(s.get(x) == v[m+x]);
        }
    }

    SlopeTrick t;
    constexpr int n = 200000;
    for (int x = 0; x < n; ++x) t.add_abs(x);
    assert(t.min() == long(n) * n / 4);
    assert(t.argmin() == std::make_pair(n/2 - 1L, n/2 + 0L));
    assert(t.get(0) == long(n) * (n - 1) / 2);
}
