#include "geometry/all_furthest_neighbors.hpp"
#include "geometry/convex_hull.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

void check(const std::vector<Point>& p) {
    auto ans = all_furthest_neighbors(p);
    int n = int(p.size());
    assert(int(ans.size()) == n);
    for (int i = 0; i < n; ++i) {
        int best = -1;
        __int128_t d = -1;
        for (int k = 1; k < n; ++k) {
            int j = (i + k) % n;
            __int128_t x = __int128_t(p[i].x) - p[j].x, y = __int128_t(p[i].y) - p[j].y;
            if (x * x + y * y > d) {
                d = x * x + y * y;
                best = j;
            }
        }
        assert(ans[i] == best);
    }
}

int main() {
    check({});
    check({{1, 2}});
    check({{-2, -3}, {7, 9}});
    check({{0, 0}, {4, 3}, {3, 4}});
    check({{0, 0}, {10, 0}, {7, 7}, {0, 12}}); // 原点からの距離の二乗は 100, 98, 144。単峰ではない。
    check({{std::numeric_limits<long>::min(), 0}, {1, 0}, {1, 1}, {0, 1}});
    check({{0, 0}, {999999999, 1}, {999999998, 1}}); // 面積が 1/2 の細い三角形。

    // 同距離の有無、始点や向きによらず、入力の周順で最初に現れる最遠点を返す。
    std::mt19937 rng(82659);
    for (int t = 0; t < 2000; ++t) {
        std::vector<Point> p;
        int width = t % 2 == 0 ? 5 : 100000;
        for (int i = 0; i < 50; ++i) p.emplace_back(rng() % width, rng() % width);
        auto hull = convex_hull(p);
        std::rotate(hull.begin(), hull.begin() + rng() % hull.size(), hull.end());
        check(hull);
        std::reverse(hull.begin(), hull.end());
        check(hull);
    }
}
