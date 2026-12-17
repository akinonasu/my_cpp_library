#include "geometry/polygon_moments.hpp"

#include <algorithm>
#include <cassert>
#include <vector>

// 先頭の頂点を基準とする三角形分割で、原点を基準とする実装と照合する。
void check_slices(const std::vector<Point>& p) {
    PolygonMoments polygon(p);
    int n = int(p.size());
    for (int l = 0; l <= n; ++l) {
        __int128_t area = 0, mx = 0, my = 0;
        for (int k = 0; k <= n; ++k) {
            if (k >= 3) {
                auto a = p[l % n], b = p[(l + k - 2) % n], c = p[(l + k - 1) % n];
                __int128_t d = cross_wide(a, b, c);
                area += d;
                mx += d * (__int128_t(a.x) + b.x + c.x);
                my += d * (__int128_t(a.y) + b.y + c.y);
            }
            auto s = polygon.slice(l, l + k);
            assert(s.signed_area2 == area && s.moment_x6 == mx && s.moment_y6 == my);
        }
    }
}

int main() {
    check_slices({});
    check_slices({{3, 5}});
    check_slices({{2, 1}, {3, 4}});
    check_slices({{1, 2}, {2, 4}, {3, 6}});
    check_slices({{0, 0}, {4, 0}, {4, 1}, {1, 1}, {1, 4}, {0, 4}});
    std::vector<Point> p = {{0, 0}, {6, 0}, {6, 3}, {0, 3}};
    check_slices(p);
    PolygonMoments polygon(p);
    polygon.dump();
    auto [x, y] = polygon.slice(2, 5).centroid();
    assert(x == 2 && y == 2);
    auto [cx, cy] = polygon.slice(0, 4).centroid();
    assert(cx == 3 && cy == 1.5L);
    std::reverse(p.begin(), p.end());
    check_slices(p);
    auto cw = PolygonMoments(p).slice(0, 4);
    assert(cw.signed_area2 == -36);
    assert(cw.centroid() == polygon.slice(0, 4).centroid());

    // 巨大な外積が相殺されて半単位の面積だけが残る。
    long a = 1000000000000L;
    check_slices({{a, a}, {a + 1, a}, {a, a + 1}});
    check_slices({{-a, -a}, {a, -a}, {a, a}, {-a, a}});
}
