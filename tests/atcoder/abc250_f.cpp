#include "geometry/geometry.hpp"
#include "geometry/polygon.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> p(n);
    for (auto& a : p) std::cin >> a.x >> a.y;
    long total = long(polygon_area2(p));
    auto triangle = [&](int i, int j, int k) {
        return long(cross_wide(p[i % n], p[j % n], p[k % n]));
    };

    // 反時計回りに l から r までを切り取った面積の 2 倍を保つ。
    // r を進めると増え、l を進めると減るので、全体の 1/4 をまたぐ前後だけを調べる。
    long piece = 0, ans = total;
    int r = 1;
    for (int l = 0; l < n; ++l) {
        while (r < l + n - 2 && 4 * piece < total) {
            piece += triangle(l, r, r + 1);
            ++r;
        }
        ans = std::min(ans, std::abs(total - 4 * piece));
        if (r > l + 2) {
            long prev = piece - triangle(l, r - 1, r);
            ans = std::min(ans, std::abs(total - 4 * prev));
        }
        piece -= triangle(l, l + 1, r);
    }
    std::cout << ans << '\n';
}
