#include "geometry/minimum_enclosing_circle.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

// 中心候補を 1 点・2 点の中点・3 点の外心から全列挙し、各候補からの最大距離を最小化。
EnclosingCircle brute(const std::vector<Point>& p) {
    if (p.empty()) return {};
    EnclosingCircle best{0, 0, std::numeric_limits<long double>::max()};
    auto check = [&](long double x, long double y) {
        long double r = 0;
        for (Point q : p) r = std::max(r, std::hypot(x - q.x, y - q.y));
        if (r < best.radius) best = {x, y, r};
    };
    int n = int(p.size());
    auto norm = [](Point a) { return __int128_t(a.x) * a.x + __int128_t(a.y) * a.y; };
    for (int i = 0; i < n; ++i) {
        Point a = p[i];
        check(a.x, a.y);
        for (int j = 0; j < i; ++j) {
            Point b = p[j];
            check((a.x + b.x) / 2.L, (a.y + b.y) / 2.L);
            for (int k = 0; k < j; ++k) {
                Point c = p[k];
                long double d = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
                if (!d) continue;
                auto x = norm(a) * (b.y - c.y) + norm(b) * (c.y - a.y) + norm(c) * (a.y - b.y);
                auto y = norm(a) * (c.x - b.x) + norm(b) * (a.x - c.x) + norm(c) * (b.x - a.x);
                check(x / d, y / d);
            }
        }
    }
    return best;
}

void verify(const std::vector<Point>& p, EnclosingCircle want, std::uint64_t seed) {
    auto [x, y, r] = minimum_enclosing_circle(p, seed);
    auto [circle, boundary] = minimum_enclosing_circle_with_boundary(p, seed);
    assert(circle.x == x && circle.y == y && circle.radius == r);
    assert(boundary.size() == p.size());
    auto near = [](long double a, long double b) {
        return std::abs(a - b) <= 32 * std::numeric_limits<long double>::epsilon() * (1 + std::abs(b));
    };
    assert(near(x, want.x) && near(y, want.y) && near(r, want.radius));
    for (Point q : p) {
        auto dist = std::hypot(x - q.x, y - q.y);
        assert(dist <= r || near(dist, r));
    }
}

int main() {
    assert(minimum_enclosing_circle({}).radius == 0);
    assert(minimum_enclosing_circle_with_boundary({}).second.empty());
    verify({{4, -7}, {4, -7}, {4, -7}}, {4, -7, 0}, 1);
    constexpr long b = 1'000'000'000;
    for (int seed = 0; seed < 64; ++seed) {
        auto check = [&](const std::vector<Point>& p, const std::vector<bool>& want) {
            assert(minimum_enclosing_circle_with_boundary(p, seed).second == want);
        };
        check({{2, -1}}, {1});
        check({{1, 1}, {1, 1}}, {1, 1});
        check({{2, 0}, {3, 0}, {-1, 0}, {3, 0}}, {0, 1, 1, 1});
        check({{-b, -b}, {b, -b}, {0, 0}, {b, b}, {-b, b}}, {1, 1, 0, 1, 1});
        // (0, b) は円のわずか内側、(±1, b) は円周上。
        check({{-b, 0}, {0, b}, {b, 0}, {1, b}, {-1, b}}, {1, 0, 1, 1, 1});
        verify({{-b, -b}, {b, -b}, {0, b}}, {0, -b / 4, 5 * b / 4}, seed);
        // 直径の円からの距離の二乗の差は 1。中心の微小なずれも確認する。
        verify({{-b, 0}, {b, 0}, {1, b}}, {0, 1 / (2.L * b), b}, seed);
        verify({{-b, -b}, {b, b}, {0, 0}, {-b, -b}}, {0, 0, b * std::sqrt(2.L)}, seed);
        verify({{-b, -b}, {-1, -2}, {b - 1, b - 3}},
               {-0.5L, -1.5L, std::hypot(b - 0.5L, b - 1.5L)}, seed);
    }
    std::mt19937_64 rng(9053);
    for (int mask = 0; mask < 512; ++mask) {
        std::vector<Point> p;
        for (int i = 0; i < 9; ++i)
            if (mask >> i & 1) p.emplace_back(i / 3, i % 3);
        verify(p, brute(p), rng());
    }
    for (int trial = 0; trial < 5000; ++trial) {
        long limit = trial % 2 ? 6 : b;
        auto coord = [&] { return long(rng() % (2 * limit + 1)) - limit; };
        std::vector<Point> p(rng() % 11);
        for (auto& q : p) q = {coord(), coord()};
        verify(p, brute(p), rng());
    }
    std::vector<Point> line;
    for (int i = -100000; i <= 100000; ++i) line.emplace_back(i, 7);
    verify(line, {0, 7, 100000}, rng());
}
