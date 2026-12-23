#include "geometry/geometry.hpp"
#include "math/rational.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

// 傾き |t| <= 1 の直線に限ると、各点の最短移動は縦に動かす |y-t*x|。
Rational shallow_cost(const std::vector<Point>& points) {
    std::vector<std::pair<Rational, long>> slopes;
    long total = 0;
    for (auto [x, y] : points) {
        if (x == 0) continue;  // |y| は傾きによらない。
        long w = std::abs(x);
        slopes.emplace_back(Rational(y, x), w);
        total += w;
    }
    // |y-t*x| = |x| * |t-y/x|。重み付き中央値を [-1,1] に収めれば最小になる。
    std::sort(slopes.begin(), slopes.end());
    Rational t = 0;
    long prefix = 0;
    for (auto [s, w] : slopes) {
        prefix += w;
        if (2 * prefix >= total) {
            t = std::clamp(s, Rational(-1), Rational(1));
            break;
        }
    }
    Point dir(t.den(), t.num());
    long sum = 0;
    for (Point p : points) sum += std::abs(cross(dir, p));  // 分母をそろえたまま最後に約分。
    return Rational(sum, t.den());
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x;
    for (auto& p : points) std::cin >> p.y;
    // 比例条件は全点が原点を通る同一直線上にあること。軸を交換すれば垂直な直線も含められる。
    Rational ans = shallow_cost(points);
    for (auto& p : points) std::swap(p.x, p.y);
    ans = std::min(ans, shallow_cost(points));
    std::cout << ans.num() << ' ' << ans.den() << '\n';
}
