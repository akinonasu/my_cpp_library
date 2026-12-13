#include "geometry/circle/circle_intersections.hpp"

#include <cassert>
#include <cmath>
#include <random>

int main() {
    auto check = [](Point a, long r, Point b, long s, Point p) {
        auto ab = circle_intersections(a, r, b, s);
        auto square = [](long x) { return __int128_t(x) * x; };
        auto d = squared_distance(a, b);
        int expected = 2;
        if (a == b && r == s)
            expected = r == 0 ? 1 : -1;
        else if (d > square(r + s) || d < square(r - s))
            expected = 0;
        else if (d == square(r + s) || d == square(r - s))
            expected = 1;
        assert(ab.count == expected);
        auto on_circle = [](Point c, long radius, long double x, long double y) {
            return std::abs(std::hypot(x - c.x, y - c.y) - radius) < 1e-8L;
        };
        for (int i = 0; i < ab.count; ++i) {
            auto [x, y] = ab.points[i];
            assert(on_circle(a, r, x, y) && on_circle(b, s, x, y));
            if (ab.count == 2) {
                long double side = (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
                assert(i == 0 ? side > 0 : side < 0);
            }
        }
        if (b == p) return;
        auto line = circle_line_intersections(a, r, b, p);
        // 直線 b + t(p-b) を円の式に代入し、二次方程式の判別式と照合する。
        Point delta = p - b;
        auto dot = dot_wide(a - b, delta);
        auto det = dot * dot - dot_wide(delta, delta) * (d - square(r));
        assert(line.count == (det < 0 ? 0 : det > 0 ? 2
                                                    : 1));
        for (int i = 0; i < line.count; ++i) {
            auto [x, y] = line.points[i];
            assert(on_circle(a, r, x, y));
            auto area = delta.x * (y - b.y) - delta.y * (x - b.x);
            assert(std::abs(area) < 1e-8L * std::hypot(delta.x, delta.y));
            if (line.count == 2) {
                long double along = delta.x * (x - a.x) + delta.y * (y - a.y);
                assert(i == 0 ? along > 0 : along < 0);
            }
        }
    };
    for (int x = -5; x <= 5; ++x)
        for (int y = -5; y <= 5; ++y)
            for (int r = 0; r <= 6; ++r)
                for (int s = 0; s <= 6; ++s) check({0, 0}, r, {x, y}, s, {4, 3});
    constexpr long lim = 1'000'000'000;
    check({-lim, -lim}, lim, {lim, lim}, 0, {-lim, lim});
    check({lim, lim}, lim, {-lim, -lim}, lim, {lim, lim});
    check({-lim, 0}, lim, {lim, 0}, lim, {lim, 1});
    check({-lim, 0}, lim, {lim, 1}, lim, {-lim, -1});
    check({0, 0}, lim, {lim - 1, 1}, 1, {lim, 0});
    check({0, 0}, lim, {0, lim}, 0, {1, lim});
    std::mt19937 rng(12345);
    auto coord = [&]() { return long(rng() % (2 * lim + 1)) - lim; };
    for (int i = 0; i < 10000; ++i)
        check({coord(), coord()}, std::abs(coord()), {coord(), coord()}, std::abs(coord()), {coord(), coord()});
}
