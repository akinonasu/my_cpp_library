#include "geometry/arg_sort.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    // 問題の偏角は (-π, π]。下半平面を先にし、原点は角 0、負の x 軸は角 π とする。
    std::sort(points.begin(), points.end(), [](Point a, Point b) {
        if ((a.y < 0) != (b.y < 0)) return a.y < 0;
        return ArgLess{}(a, b);
    });
    for (auto p : points) std::cout << p.x << ' ' << p.y << '\n';
}
