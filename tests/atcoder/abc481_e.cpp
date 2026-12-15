#include "geometry/arg_sort.hpp"
#include "geometry/geometry.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<Point> points(n);
        for (auto& p : points) std::cin >> p.x >> p.y;

        // 片側に入る星は、偏角順に円を一周したときの幅 180 度未満の連続区間になる。
        auto stars = arg_sort(points);
        int ans = 0, r = 0;
        for (int l = 0; l < n; ++l) {
            r = std::max(r, l + 1);
            // 原点と 2 星は一直線上にないので、反時計回りに 180 度未満なら外積は正。
            while (r < l + n && cross_wide(stars[l], stars[r % n]) > 0) ++r;
            ans = std::max(ans, r - l);
        }
        std::cout << ans << '\n';
    }
}
