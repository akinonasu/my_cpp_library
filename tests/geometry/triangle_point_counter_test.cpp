#include "geometry/triangle_point_counter.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

// 原点を基準に面積を計算し、3 個の小三角形への分割と比較する。
__int128_t area(Point a, Point b, Point c) {
    auto term = [](Point u, Point v) { return __int128_t(u.x) * v.y - __int128_t(u.y) * v.x; };
    auto s = term(a, b) + term(b, c) + term(c, a);
    return s < 0 ? -s : s;
}

void check(const std::vector<Point>& v, const std::vector<Point>& p) {
    TrianglePointCounter counter(v, p);
    int n = int(v.size());
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                int expected = 0;
                for (auto q : p) {
                    auto a = area(v[i], v[j], q), b = area(v[j], v[k], q), c = area(v[k], v[i], q);
                    if (a && b && c && a + b + c == area(v[i], v[j], v[k])) ++expected;
                }
                assert(counter.count(i, j, k) == expected);
            }
        }
    }
}

int main() {
    TrianglePointCounter counter({{0, 0}, {4, 0}, {0, 4}}, {{1, 1}, {1, 1}, {2, 2}, {0, 0}, {1, 0}});
    assert(counter.count(0, 1, 2) == 2);
    assert(counter.count(2, 1, 0) == 2);
    assert(counter.count(0, 0, 1) == 0);
    counter.dump();

    check({}, {});
    check({{1, 0}, {0, 2}, {0, 0}}, {});
    std::vector<Point> grid;
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) grid.emplace_back(x, y);
    }
    for (auto p : grid) check(grid, {p});
    check(grid, grid);
    check({{std::numeric_limits<long>::min(), 0}, {std::numeric_limits<long>::max(), 0}, {0, 2}}, {{0, 1}, {0, 0}, {0, 2}, {0, 3}});

    std::mt19937 rng(20261215);
    for (int t = 0; t < 200; ++t) {
        auto coordinate = [&] { return int(rng() % 9) - 4; };
        std::vector<Point> v(8), p(20);
        for (auto& q : v) q = {coordinate(), coordinate()};
        for (auto& q : p) q = {coordinate(), coordinate()};
        check(v, p);
    }
}
