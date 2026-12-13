#include "geometry/sweep/count_orthogonal_intersections.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using Seg = std::array<long, 3>;

long brute(const std::vector<Seg>& h, const std::vector<Seg>& v) {
    long ans = 0;
    for (auto [xl, xr, y] : h) {
        for (auto [x, yl, yr] : v) ans += xl <= x && x <= xr && yl <= y && y <= yr;
    }
    return ans;
}

int main() {
    assert(count_orthogonal_intersections({}, {}) == 0);
    assert(count_orthogonal_intersections({{1, 2, 3}, {1, 2, 3}}, {}) == 0);
    assert(count_orthogonal_intersections({}, {{1, 2, 3}, {1, 2, 3}}) == 0);
    assert(count_orthogonal_intersections({{3, 3, 5}, {3, 3, 5}}, {{3, 5, 5}, {3, 5, 5}}) == 4);
    assert(count_orthogonal_intersections({{0, 2, 1}, {2, 4, 1}, {2, 2, 1}},
                                          {{2, -1, 1}, {2, 1, 4}, {2, 1, 1}}) == 9);
    assert(count_orthogonal_intersections({{LONG_MIN, LONG_MAX, LONG_MAX}, {LONG_MIN, LONG_MAX, LONG_MIN}},
                                          {{LONG_MIN, LONG_MIN, LONG_MAX}, {LONG_MAX, LONG_MIN, LONG_MAX}}) == 4);
    std::mt19937_64 rng(928217);
    auto coord = [&] {
        long v = long(rng() % 13) - 6;
        if (v == -6) return LONG_MIN;
        if (v == 6) return LONG_MAX;
        return v;
    };
    for (int trial = 0; trial < 6000; ++trial) {
        std::vector<Seg> h(rng() % 17), v(rng() % 17);
        for (auto& s : h) {
            s = {coord(), coord(), coord()};
            if (s[0] > s[1]) std::swap(s[0], s[1]);
        }
        for (auto& s : v) {
            s = {coord(), coord(), coord()};
            if (s[1] > s[2]) std::swap(s[1], s[2]);
        }
        assert(count_orthogonal_intersections(h, v) == brute(h, v));
    }
    constexpr int n = 100000;
    std::vector<Seg> h, v;
    for (int i = 0; i < n; ++i) {
        h.push_back({0, n - 1, i});
        v.push_back({i, 0, n - 1});
    }
    assert(count_orthogonal_intersections(h, v) == long(n) * n);
}
