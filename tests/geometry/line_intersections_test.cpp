#include "geometry/line_intersections.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <limits>
#include <vector>

int main() {
    auto same = [](RealPoint p, long double x, long double y) {
        auto close = [](long double a, long double b) { return std::abs(a - b) <= 1e-15L * (1 + std::abs(b)); };
        return close(p.x, x) && close(p.y, y);
    };
    auto det = [](Point u, Point v) { return u.x * v.y - u.y * v.x; };
    auto inside = [&](Point p, Point a, Point b) {
        return det(b - a, p - a) == 0 && (p.x - a.x) * (p.x - b.x) <= 0 && (p.y - a.y) * (p.y - b.y) <= 0;
    };
    // 小座標を全探索。媒介変数 t,s を整数比として [0,1] と比較する別解と照合する。
    auto check = [&](Point a, Point b, Point c, Point d) {
        Point u = b - a, v = d - c;
        long den = det(u, v), t = det(c - a, v), s = det(c - a, u);
        if (den < 0) den = -den, t = -t, s = -s;
        auto seg = segment_intersection(a, b, c, d);
        if (a != b && c != d) {
            auto line = line_intersection(a, b, c, d);
            auto coeff = line_intersection(Line(a, b), Line(c, d));
            int count = den != 0 ? 1 : t == 0 ? -1 : 0;
            assert(line.count == count && coeff.count == count);
            if (count == 1) {
                long double ratio = static_cast<long double>(t) / den;
                long double x = a.x + ratio * u.x, y = a.y + ratio * u.y;
                assert(same(line.points[0], x, y) && same(coeff.points[0], x, y));
                bool meet = 0 <= t && t <= den && 0 <= s && s <= den;
                assert(seg.count == int(meet));
                if (meet) assert(same(seg.points[0], x, y));
                return;
            }
        }
        // 平行・退化の場合、両方の線分に含まれる端点だけを集めればよい。
        std::array<Point, 4> ends{a, b, c, d};
        std::sort(ends.begin(), ends.end());
        std::vector<Point> shared;
        for (Point p : ends)
            if (inside(p, a, b) && inside(p, c, d) && (shared.empty() || shared.back() != p)) shared.push_back(p);
        assert(seg.count == (shared.empty() ? 0 : shared.size() == 1 ? 1 : -1));
        if (!shared.empty()) assert(same(seg.points[0], shared.front().x, shared.front().y));
        if (shared.size() >= 2) assert(same(seg.points[1], shared.back().x, shared.back().y));
    };

    std::vector<Point> grid;
    for (int x = -2; x <= 2; ++x)
        for (int y = -2; y <= 2; ++y) grid.emplace_back(x, y);
    for (Point a : grid)
        for (Point b : grid)
            for (Point c : grid)
                for (Point d : grid) check(a, b, c, d);

    constexpr long k = 1'000'000'000;
    auto small = segment_intersection({-k, -1}, {k - 1, 1}, {0, -7}, {0, 7});
    assert(small.count == 1 && small.points[0].x == 0 && small.points[0].y == 1.L / (2 * k - 1));
    constexpr long n = k / 2;
    auto far = line_intersection({0, 0}, {n, n - 1}, {0, n}, {n - 1, 2 * n - 2});
    assert(far.count == 1 && same(far.points[0], 1.L * n * n * (n - 1), 1.L * n * (n - 1) * (n - 1)));

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    auto wide = line_intersection(Line(hi, lo, hi), Line(hi, hi, lo));
    assert(wide.count == 1 && std::abs(wide.points[0].x * hi - 1) < 1e-15L && wide.points[0].y == 1);
}
