#include "geometry/enumerate_close_pairs.hpp"
#include "geometry/geometry.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<Point>& points, long k) {
    // 差の絶対値を符号なし 128 bit に移し、二乗和を作らずに全組を調べる。
    auto square = [](long a, long b) {
        __uint128_t d = a < b ? __int128_t(b) - a : __int128_t(a) - b;
        return d * d;
    };
    std::vector<std::pair<int, int>> expected;
    if (k >= 0) {
        auto r2 = square(k, 0);
        for (int i = 0; i < int(points.size()); ++i) {
            for (int j = i + 1; j < int(points.size()); ++j) {
                auto x2 = square(points[i].x, points[j].x);
                auto y2 = square(points[i].y, points[j].y);
                if (x2 <= r2 && y2 <= r2 - x2) expected.emplace_back(i, j);
            }
        }
    }
    assert(enumerate_close_pairs(points, k) == expected);
}

int main() {
    check({}, 0);
    check({{0, 0}}, 10);
    check({{0, 0}, {5, 0}, {3, 4}, {-3, 4}, {3, 5}, {-5, 0}, {0, 0}}, 5);
    check({{-1, 0}, {4, 0}, {4, 1}, {-6, 0}}, 5);
    check(std::vector<Point>(100, {-1, -1}), 0);
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    std::vector<Point> ends = {{lo, lo}, {lo, lo}, {lo + 1, lo}, {-1, -1}, {0, 0}, {hi, hi}, {hi, lo}, {0, hi}, {hi, 0}, {0, lo}};
    for (long k : {lo, -1L, 0L, 1L, 2L, hi / 2, hi - 1, hi}) check(ends, k);

    std::mt19937_64 rng(234);
    for (int trial = 0; trial < 2000; ++trial) {
        std::vector<Point> points(rng() % 41);
        for (auto& p : points) {
            if (trial % 3 == 0)
                p = {long(rng()), long(rng())};
            else
                p = {long(rng() % 31) - 15, long(rng() % 31) - 15};
        }
        check(points, trial % 3 == 0 ? long(rng() >> 1) : long(rng() % 20));
    }
}
