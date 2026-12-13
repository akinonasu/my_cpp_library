#include "geometry/sweep/rectangle_coverage_areas.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using Rect = std::array<long, 4>;
using Areas = std::vector<__uint128_t>;

// 各座標の間の小領域を列挙し、全長方形との包含関係を直接検査する。
Areas brute(const std::vector<Rect>& rects, int k) {
    std::vector<long> xs, ys;
    for (auto [xl, xr, yl, yr] : rects) {
        xs.push_back(xl);
        xs.push_back(xr);
        ys.push_back(yl);
        ys.push_back(yr);
    }
    std::sort(xs.begin(), xs.end());
    std::sort(ys.begin(), ys.end());
    Areas ans(k);
    for (int i = 1; i < int(xs.size()); ++i) {
        for (int j = 1; j < int(ys.size()); ++j) {
            int count = 0;
            for (auto [xl, xr, yl, yr] : rects)
                count += xl <= xs[i - 1] && xs[i - 1] < xr && yl <= ys[j - 1] && ys[j - 1] < yr;
            __uint128_t w = __int128_t(xs[i]) - xs[i - 1];
            __uint128_t h = __int128_t(ys[j]) - ys[j - 1];
            for (int s = 0; s < std::min(count, k); ++s) ans[s] += w * h;
        }
    }
    return ans;
}

int main() {
    assert(rectangle_coverage_areas({}, 0).empty());
    assert(rectangle_coverage_areas({}, 4) == Areas(4));
    Rect all{LONG_MIN, LONG_MAX, LONG_MIN, LONG_MAX};
    __uint128_t full = __uint128_t(ULONG_MAX) * ULONG_MAX;
    assert((rectangle_coverage_areas({all, all}, 3) == Areas{full, full, 0}));
    assert((rectangle_coverage_areas({{0, 2, 0, 2}, {2, 4, 0, 2}, {2, 2, 0, 2}}, 2) == Areas{8, 0}));
    std::mt19937 rng(1442);
    for (int trial = 0; trial < 5000; ++trial) {
        auto coord = [&]() -> long {
            int x = int(rng() % 11) - 5;
            if (x == -5) return LONG_MIN;
            if (x == 5) return LONG_MAX;
            return x;
        };
        std::vector<Rect> a(rng() % 11);
        for (auto& [xl, xr, yl, yr] : a) {
            xl = coord();
            xr = coord();
            yl = coord();
            yr = coord();
            if (xl > xr) std::swap(xl, xr);
            if (yl > yr) std::swap(yl, yr);
        }
        int k = int(rng() % 13);
        assert(rectangle_coverage_areas(a, k) == brute(a, k));
    }
    constexpr int n = 100000;
    std::vector<Rect> a;
    for (int i = 0; i < n; ++i) a.push_back({i, i + 2, i, i + 2});
    assert((rectangle_coverage_areas(a, 3) == Areas{3 * n + 1, n - 1, 0}));
}
