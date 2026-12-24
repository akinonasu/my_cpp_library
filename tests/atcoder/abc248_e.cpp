#include "geometry/geometry.hpp"
#include "math/choose2.hpp"

#include <iostream>
#include <map>
#include <vector>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    if (k == 1) {
        std::cout << "Infinity\n";
        return 0;
    }

    // Line は係数の符号と共通因子をそろえるので、同じ直線は同じキーになる。
    std::map<Line, int> pairs;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) ++pairs[Line(points[i], points[j])];
    }

    // m 点を通る直線はちょうど choose2(m) 組の点対から作られる。
    int ans = 0;
    for (const auto& [line, count] : pairs) {
        if (count >= choose2(k)) ++ans;
    }
    std::cout << ans << '\n';
}
