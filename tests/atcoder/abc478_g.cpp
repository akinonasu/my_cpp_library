#include "geometry/convex_hull.hpp"
#include "geometry/minkowski_sum.hpp"
#include "geometry/polygon.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, p, q;
    std::cin >> n >> p >> q;
    std::vector<Point> points(n);
    for (auto& a : points) std::cin >> a.x >> a.y;

    // 各 i < j は、左右の区間に初めて分かれる段で一度だけ扱う。
    // 内分点を (p+q) 倍した q*P_i + p*P_j の凸包は、左右の凸包のミンコフスキー和。
    std::vector<Point> candidates;
    for (int width = 1; width < n; width *= 2) {
        for (int l = 0; l + width < n; l += 2 * width) {
            int mid = l + width, r = std::min(mid + width, n);
            std::vector<Point> left, right;
            for (int i = l; i < mid; ++i) left.push_back(points[i] * q);
            for (int j = mid; j < r; ++j) right.push_back(points[j] * p);
            auto hull = minkowski_sum(convex_hull(left), convex_hull(right));
            candidates.insert(candidates.end(), hull.begin(), hull.end());
        }
    }

    // 面積は座標の倍率の 2 乗に比例する。面積の 2 倍から既約分数に戻す。
    long x = long(polygon_area2(convex_hull(candidates)));
    long y = 2L * (p + q) * (p + q);
    long g = std::gcd(x, y);
    std::cout << x / g << ' ' << y / g << '\n';
}
