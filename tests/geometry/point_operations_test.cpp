#include "geometry/point_operations.hpp"

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <limits>

int main() {
    static_assert(primitive_direction({-6, 9}) == Point(-2, 3));
    static_assert(undirected_direction({-6, 9}) == Point(2, -3));
    static_assert(rotate90_ccw({2, 3}) == Point(-3, 2));
    static_assert(rotate90_cw({2, 3}) == Point(3, -2));

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    assert(primitive_direction({lo, 0}) == Point(-1, 0));
    assert(primitive_direction({0, lo}) == Point(0, -1));
    assert(primitive_direction({lo, lo}) == Point(-1, -1));
    assert(primitive_direction({lo, hi}) == Point(lo, hi));
    assert(primitive_direction({hi, lo}) == Point(hi, lo));
    assert(undirected_direction({lo, 2}) == Point(-(lo / 2), -1));
    assert(undirected_direction({1, lo}) == Point(1, lo));
    assert(rotate90_ccw({lo, hi}) == Point(-hi, lo));
    assert(rotate90_cw({hi, lo}) == Point(lo, -hi));

    for (long x = -50; x <= 50; ++x) {
        for (long y = -50; y <= 50; ++y) {
            Point p{x, y}, step = p;
            // gcd を使わず、同じベクトルを作れる最大の反復回数を全列挙する。
            for (long k = 1; k <= std::max(std::abs(x), std::abs(y)); ++k) {
                if (x % k == 0 && y % k == 0) step = {x / k, y / k};
            }
            assert(primitive_direction(p) == step);
            assert(undirected_direction(p) == std::max(step, step * -1));
            assert(undirected_direction(p) == undirected_direction(p * -1));
            Point ccw = rotate90_ccw(p), cw = rotate90_cw(p);
            assert(rotate90_cw(ccw) == p && rotate90_ccw(cw) == p);
            assert(dot_wide(p, ccw) == 0 && cross_wide(p, ccw) == dot_wide(p, p));
            assert(dot_wide(p, cw) == 0 && cross_wide(p, cw) == -dot_wide(p, p));
        }
    }
}
