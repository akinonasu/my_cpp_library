#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <random>
#include <utility>
#include <vector>
#include "geometry/convex/convex_cut_area.hpp"
#include "geometry/convex/convex_hull.hpp"
#include "geometry/polygon/polygon.hpp"

// 辺ごとに交点を挿入し、切断後の頂点列から面積を計算する。
long double brute(const std::vector<Point>& p, Point a, Point b) {
    std::vector<std::pair<long double, long double>> cut;
    int n = int(p.size());
    for (int i = 0; i < n; ++i) {
        Point u = p[i], v = p[(i + 1) % n];
        long double s = cross_wide(a, b, u), t = cross_wide(a, b, v);
        if (s >= 0) cut.emplace_back(u.x, u.y);
        if (s * t < 0) {
            long double k = s / (s - t);
            cut.emplace_back(u.x + k * (v.x - u.x), u.y + k * (v.y - u.y));
        }
    }
    long double area = 0;
    for (int i = 0; i < int(cut.size()); ++i) {
        auto [x, y] = cut[i];
        auto [u, v] = cut[(i + 1) % cut.size()];
        area += x * v - y * u;
    }
    return std::abs(area) / 2;
}

void check(const std::vector<Point>& p, Point a, Point b) {
    if (a == b) return;
    long double left = convex_cut_area(p, a, b), right = convex_cut_area(p, b, a);
    assert(left >= 0 && right >= 0);
    assert(std::abs(left - brute(p, a, b)) < 1e-10L);
    assert(std::abs(left + right - polygon_area2(p) / 2.L) < 1e-10L);
}

int main() {
    check({}, {0, 0}, {1, 1});
    check({{0, 1}}, {0, 0}, {1, 1});
    check({{0, 1}, {1, 0}}, {0, 0}, {1, 1});
    check({{0, 0}, {1, 0}, {2, 0}, {2, 2}, {0, 2}}, {0, 0}, {1, 0});
    constexpr long hi = std::numeric_limits<long>::max();
    std::vector<Point> p{{hi, hi}, {hi - 4, hi}, {hi - 4, hi - 6}, {hi, hi - 6}};
    assert(convex_cut_area(p, {hi - 1, hi - 2}, {hi - 1, hi}) == 18);
    // 巨大な三角形を切り、底辺の近くの細い台形や先端だけを残す。
    p = {{0, 0}, {2, 0}, {0, hi}};
    assert(std::abs(convex_cut_area(p, {1, 1}, {0, 1}) - 2) < 1e-15L);
    assert(std::abs(convex_cut_area(p, {0, hi - 1}, {1, hi - 1}) * hi - 1) < 1e-15L);
    std::mt19937 gen(1207);
    auto point = [&] { return Point(int(gen() % 101) - 50, int(gen() % 101) - 50); };
    for (int t = 0; t < 5000; ++t) {
        std::vector<Point> points(1 + gen() % 24);
        for (auto& v : points) v = point();
        auto hull = convex_hull(points);
        std::rotate(hull.begin(), hull.begin() + gen() % hull.size(), hull.end());
        if (gen() & 1) std::reverse(hull.begin(), hull.end());
        check(hull, point(), point());
        check(hull, hull[0], point());
        for (int i = 1; i < int(hull.size()); ++i) check(hull, hull[0], hull[i]);
    }
}
