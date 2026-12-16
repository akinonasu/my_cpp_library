#include "geometry/circle_polygon_intersection_area.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <numbers>
#include <random>
#include <vector>

// 第 1 象限で円盤に入る縦の長さ min(y, sqrt(r^2 - t^2)) を 0 から x まで積分する。
// 座標の符号を加味すれば任意の長方形の面積が包除原理で求まる。
long double primitive(long double x, long double y, long double r) {
    int sign = (x < 0) == (y < 0) ? 1 : -1;
    x = std::min(std::abs(x), r);
    y = std::min(std::abs(y), r);
    long double cut = std::min(x, std::sqrt(r * r - y * y));
    auto integral = [&](long double t) {
        return (t * std::sqrt(r * r - t * t) + r * r * std::asin(t / r)) / 2;
    };
    return sign * (cut * y + integral(x) - integral(cut));
}

void check(std::vector<Point> poly, Point center, long double r, long double expected) {
    for (int pass = 0; pass < 2; ++pass) {
        long double area = circle_polygon_intersection_area(poly, center, r);
        assert(std::abs(area - expected) <= 1e-12L * std::max(1.L, expected));
        std::reverse(poly.begin(), poly.end());
    }
}

int main() {
    constexpr long double pi = std::numbers::pi_v<long double>;
    check({}, {}, 1, 0);
    check({{1, 0}}, {}, 1, 0);
    check({{-2, 0}, {2, 0}}, {}, 1, 0);
    check({{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}, {}, 0, 0);
    check({{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}, {}, 1, pi);
    check({{-2, 0}, {0, 0}, {2, 0}, {2, 2}, {-2, 2}}, {}, 1, pi / 2);
    check({{0, 0}, {1, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 0}}, {}, 1, pi / 4);
    check({{-2, -2}, {2, -2}, {2, 0}, {0, 0}, {0, 2}, {-2, 2}}, {}, 2, 3 * pi);
    check({{-5, 3}, {5, 3}, {5, 6}, {-5, 6}}, {}, 5, 25 * std::acos(0.6L) - 12);
    check({{3, 4}, {4, 3}, {7, 5}, {5, 7}}, {}, 5, 25 * std::asin(0.28L) / 2 - 3.5L);
    // 凹多角形と円の共通部分が左右に分離する。
    check({{-3, -3}, {-1, -3}, {-1, 2}, {1, 2}, {1, -3}, {3, -3}, {3, 3}, {-3, 3}}, {}, 2, 8 * pi / 3 - 2 * std::sqrt(3.L));

    constexpr long m = 1'000'000'000;
    check({{m - 1, 0}, {m, 0}, {m, 1}, {m - 1, 1}}, {}, m, 1 - 1.L / (6 * m));
    check({{m - 1, m - 1}, {m, m - 1}, {m, m}, {m - 1, m}}, {m, m}, 1, pi / 4);
    check({{-m, 1}, {m, 1}, {m, m}, {-m, m}}, {}, 1, 0);
    check({{-m, -m}, {m, -m}, {m, m}, {-m, m}}, {}, 1, pi);
    // 半径約 10^9、深さ約 10^-4 の円弓。幅の平方根を積分した近似の相対誤差は O(深さ / 半径)。
    long double radius = m - 1 + 0.0001L;
    long double depth = radius - (m - 1);
    check({{m - 1, m}, {m - 1, -m}, {m, -m}, {m, m}}, {}, radius, 4 * depth * std::sqrt(2 * radius * depth) / 3);
    long double tiny = circle_polygon_intersection_area({{0, 0}, {m, 0}, {0, m}}, {}, 1e-15L);
    assert(std::abs(tiny / 1e-30L - pi / 4) < 1e-15L);

    std::mt19937 gen(701);
    auto coord = [&] { return int(gen() % 81) - 40; };
    for (int i = 0; i < 5000; ++i) {
        Point c{coord(), coord()};
        int x = coord(), y = coord(), u = coord(), v = coord();
        long double r = (1 + gen() % 240) / 4.L;
        long double area = primitive(x, y, r) + primitive(u, v, r) - primitive(x, v, r) - primitive(u, y, r);
        // 直交する整数ベクトルで回転・5 倍し、平行移動した長方形を使う。
        auto p = [&](long a, long b) { return c + Point{3 * a - 4 * b, 4 * a + 3 * b}; };
        check({p(x, y), p(u, y), p(u, v), p(x, v)}, c, r * 5, 25 * std::abs(area));
    }
}
