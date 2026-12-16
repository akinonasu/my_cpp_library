#include "geometry/segment_distance.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <random>

void check(long double actual, long double expected) {
    assert(std::abs(actual - expected) <= 1e-15L * expected);
}

int main() {
    Point a{0, 0}, b{4, 0};
    check(point_segment_distance({2, 3}, a, b), 3);
    check(point_segment_distance({-3, 4}, a, b), 5);
    check(point_segment_distance({7, -4}, a, b), 5);
    check(point_segment_distance({4, 0}, a, b), 0);
    check(point_segment_distance({3, 4}, a, a), 5);

    check(segment_distance(a, b, {2, -1}, {2, 1}), 0);
    check(segment_distance(a, b, {2, 0}, {7, 0}), 0);
    check(segment_distance(a, b, b, {9, 1}), 0);
    check(segment_distance(a, b, {1, 1}, {2, 1}), 1);
    check(segment_distance(a, b, {7, 0}, {8, 0}), 3);
    check(segment_distance(a, b, {5, 1}, {7, 7}), std::sqrt(2.0L));
    check(segment_distance(a, a, b, b), 4);
    check(segment_distance(a, b, {3, 0}, {3, 0}), 0);

    // 最大の座標差と、巨大な積の差が 1 しかない場合。
    constexpr long m = std::numeric_limits<long>::max();
    check(segment_distance(a, a, {m, m}, {m, m}), m * std::sqrt(2.0L));
    check(segment_distance(a, {m, m}, {0, m}, {m, 0}), 0);
    Point p{m - 1, m - 2}, q{m, m - 1};
    check(point_segment_distance(p, a, q), 1 / std::hypot(static_cast<long double>(m), m - 1.0L));
    check(segment_distance(a, q, p, p), point_segment_distance(p, a, q));

    // 直交する線分の距離は各軸への射影間の距離から直接求められる。
    std::mt19937 rng(42);
    auto coord = [&] { return int(rng() % 31) - 15; };
    for (int i = 0; i < 2000; ++i) {
        int l = coord(), r = coord(), low = coord(), high = coord(), x = coord(), y = coord();
        if (l > r) std::swap(l, r);
        if (low > high) std::swap(low, high);
        long double dx = x - std::clamp(x, l, r), dy = y - std::clamp(y, low, high);
        check(segment_distance({l, y}, {r, y}, {x, low}, {x, high}), std::hypot(dx, dy));
    }
}
