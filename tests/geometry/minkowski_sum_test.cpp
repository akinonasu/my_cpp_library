#include "geometry/convex/minkowski_sum.hpp"
#include "geometry/convex/convex_hull.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

int main() {
    using Poly = std::vector<Point>;
    assert(minkowski_sum({}, {{0, 0}}).empty());
    assert((minkowski_sum({{1, 2}, {1, 2}}, {{3, 4}}) == Poly{{4, 6}}));
    assert((minkowski_sum({{2, 1}, {0, 1}}, {{2, 1}, {3, 1}}) == Poly{{2, 2}, {5, 2}}));
    Poly full{{LONG_MIN, LONG_MIN}, {LONG_MAX, LONG_MIN}, {LONG_MAX, LONG_MAX}, {LONG_MIN, LONG_MAX}};
    assert(minkowski_sum(full, {{0, 0}}) == full);
    assert(minkowski_sum({{LONG_MAX, 0}, {LONG_MIN, 0}}, {{0, LONG_MAX}, {0, LONG_MIN}}) == full);
    assert((minkowski_sum({{LONG_MIN, 0}, {0, 1}}, {{0, 0}, {LONG_MAX, -1}})
            == Poly{{LONG_MIN, 0}, {-1, -1}, {LONG_MAX, 0}, {0, 1}}));

    // 小さい凸包の全頂点対の和から直接凸包を作り直して照合する。
    std::mt19937 rng(1441);
    auto make = [&]() {
        Poly p(rng() % 16);
        for (auto& v : p) v = {int(rng() % 9) - 4, int(rng() % 9) - 4};
        p = convex_hull(p, true);
        if (p.empty()) return p;
        std::rotate(p.begin(), p.begin() + rng() % p.size(), p.end());
        if (rng() & 1) std::reverse(p.begin(), p.end());
        if (rng() & 1) p.push_back(p.back());
        if (rng() & 1) p.push_back(p.front());
        return p;
    };
    for (int trial = 0; trial < 10000; ++trial) {
        auto a = make(), b = make();
        Poly brute;
        for (Point p : a)
            for (Point q : b) brute.push_back(p + q);
        auto expected = convex_hull(brute);
        assert(minkowski_sum(a, b) == expected);
        assert(minkowski_sum(b, a) == expected);
    }
    Poly parabola;
    for (long x = -100000; x < 100000; ++x) parabola.emplace_back(x, x * x);
    auto doubled = minkowski_sum(parabola, parabola);
    assert(doubled.size() == parabola.size());
    for (int i = 0; i < int(parabola.size()); ++i) assert(doubled[i] == parabola[i] * 2);
}
