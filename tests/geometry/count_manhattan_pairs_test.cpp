#include "geometry/distance/count_manhattan_pairs.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

int main() {
    using Wide = __int128_t;
    auto check = [](const std::vector<Point>& p, Wide d) {
        auto diff = [](long a, long b) { return a < b ? Wide(b) - a : Wide(a) - b; };
        long expected = 0;
        for (int i = 0; i < int(p.size()); ++i)
            for (int j = 0; j < i; ++j) expected += diff(p[i].x, p[j].x) + diff(p[i].y, p[j].y) <= d;
        assert(count_manhattan_pairs(p, d) == expected);
    };
    check({}, 0);
    check({{3, 5}}, -1);
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    for (Wide d : std::vector<Wide>{std::numeric_limits<Wide>::min(), -1, 0, 1, hi, Wide(hi) + 1,
                                    (Wide(1) << 64) - 1, (Wide(1) << 65) - 3, (Wide(1) << 65) - 2,
                                    std::numeric_limits<Wide>::max()}) {
        check({{lo, lo}, {lo, hi}, {hi, lo}, {hi, hi}, {0, 0}, {hi, hi}, {-1, 2}}, d);
    }
    std::mt19937_64 rng(5343);
    for (int t = 0; t < 2000; ++t) {
        std::vector<Point> p(rng() % 40);
        for (auto& [x, y] : p) {
            x = long(rng() % 13) - 6;
            y = long(rng() % 13) - 6;
        }
        check(p, rng() % 25);
        check(p, 0);
        for (auto& [x, y] : p) {
            x = long(rng());
            y = long(rng());
        }
        check(p, Wide(rng()) + rng());
    }
    constexpr int n = 200000;
    std::vector<Point> p(n, {lo, hi});
    assert(count_manhattan_pairs(p, 0) == long(n) * (n - 1) / 2);
    for (int i = 0; i < n; ++i) p[i].x = i;
    assert(count_manhattan_pairs(p, 1) == n - 1);
}
