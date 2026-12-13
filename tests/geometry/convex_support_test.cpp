#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>
#include "geometry/convex/convex_hull.hpp"
#include "geometry/convex/convex_support.hpp"

void check(const std::vector<Point>& poly, Point dir) {
    int best = -1;
    for (int i = 0; i < int(poly.size()); ++i) {
        if (best == -1 || dot_wide(poly[i], dir) > dot_wide(poly[best], dir)) best = i;
    }
    assert(convex_support(poly, dir) == best);
}

int main() {
    check({}, {});
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    std::vector<Point> box{{lo, lo}, {hi, lo}, {hi, hi}, {lo, hi}};
    assert(convex_support(box, {lo, lo}) == 0); // 最大内積は 2^127
    assert(convex_support(box, {hi, lo}) == 1);
    assert(convex_support(box, {hi, hi}) == 2);
    assert(convex_support(box, {lo, hi}) == 3);
    assert(convex_support(box, {0, hi}) == 2);
    for (int mask = 1; mask < 512; ++mask) {
        std::vector<Point> points;
        for (int i = 0; i < 9; ++i)
            if (mask >> i & 1) points.emplace_back(i / 3, i % 3);
        auto p = convex_hull(points);
        for (int rev = 0; rev < 2; ++rev) {
            for (int start = 0; start < int(p.size()); ++start) {
                for (int x = -2; x <= 2; ++x) {
                    for (int y = -2; y <= 2; ++y) check(p, {x, y});
                }
                std::rotate(p.begin(), p.begin() + 1, p.end());
            }
            std::reverse(p.begin(), p.end());
        }
    }
    std::mt19937 gen(4792);
    auto coord = [&] { return int(gen() % 2001) - 1000; };
    for (int t = 0; t < 2000; ++t) {
        std::vector<Point> points(2 + gen() % 60);
        for (auto& p : points) p = {coord(), coord()};
        auto p = convex_hull(points);
        std::rotate(p.begin(), p.begin() + gen() % p.size(), p.end());
        if (gen() & 1) std::reverse(p.begin(), p.end());
        for (int i = 0; i < 10; ++i) check(p, {coord(), coord()});
        for (int i = 0; i < int(p.size()); ++i) {
            auto e = p[(i + 1) % p.size()] - p[i];
            check(p, {-e.y, e.x});
            check(p, {e.y, -e.x});
        }
    }
}
