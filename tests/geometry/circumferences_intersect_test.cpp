#include "geometry/circle_intersections.hpp"

#include <cassert>
#include <cstdint>
#include <random>

void check(Point a, long r, Point b, long s) {
    // 二つの円の方程式の差から得た直線と第一の円の交点が存在するかを判別する。
    __int128_t dx = __int128_t(b.x) - a.x, dy = __int128_t(b.y) - a.y;
    __int128_t d = dx * dx + dy * dy, rr = __int128_t(r) * r, ss = __int128_t(s) * s;
    __int128_t k = d + rr - ss;
    bool expected = d == 0 ? rr == ss : k * k <= 4 * d * rr;
    assert(circumferences_intersect(a, r, b, s) == expected);
    assert(circumferences_intersect(b, s, a, r) == expected);
    assert((circle_intersections(a, r, b, s).count != 0) == expected);
}

int main() {
    assert(circumferences_intersect({0, 0}, 2, {4, 0}, 2));  // 外接
    assert(circumferences_intersect({0, 0}, 4, {3, 0}, 1));  // 内接
    assert(circumferences_intersect({0, 0}, 4, {4, 0}, 1));  // 2 交点
    assert(!circumferences_intersect({0, 0}, 4, {2, 0}, 1));  // 円板の包含だけ
    assert(!circumferences_intersect({0, 0}, 4, {6, 0}, 1));  // 外離
    assert(circumferences_intersect({0, 0}, 4, {0, 0}, 4));  // 一致
    assert(!circumferences_intersect({0, 0}, 4, {0, 0}, 1));  // 同心異径
    assert(circumferences_intersect({0, 0}, 0, {0, 0}, 0));
    assert(!circumferences_intersect({0, 0}, 0, {1, 0}, 0));
    assert(circumferences_intersect({0, 0}, 0, {1, 0}, 1));
    assert(!circumferences_intersect({0, 0}, 0, {0, 0}, 1));

    for (int x = -10; x <= 10; ++x)
        for (int y = -10; y <= 10; ++y)
            for (int r = 0; r <= 10; ++r)
                for (int s = 0; s <= 10; ++s) check({-2, 3}, r, {x - 2, y + 3}, s);

    constexpr long m = 1'000'000'000;
    check({-m, 0}, m, {m, 0}, m);
    check({-m, 0}, m, {m, 1}, m);
    check({-m, 0}, m, {m - 1, 0}, m);
    check({0, 0}, m, {m - 1, 0}, 1);
    check({0, 0}, m, {m - 1, 1}, 1);
    check({0, 0}, m, {m - 2, 1}, 1);
    check({-m, -m}, m, {m, m}, m);
    check({m, m}, m, {m, m}, m);
    check({m, m}, m, {m, m}, 0);
    check({-m, -m}, 0, {m, m}, 0);
    check({-m, -m}, m, {0, -m}, 0);

    std::mt19937 rng(460259);
    auto coord = [&]() { return long(rng() % (2 * m + 1)) - m; };
    auto radius = [&]() { return long(rng() % (m + 1)); };
    for (int i = 0; i < 100000; ++i) check({coord(), coord()}, radius(), {coord(), coord()}, radius());
}
