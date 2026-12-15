#include "geometry/circle_intersections.hpp"
#include "geometry/geometry.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        Point a, b;
        long r, s;
        std::cin >> a.x >> a.y >> r >> b.x >> b.y >> s;
        // 円周が一致すると交点数は -1 になるので、正かどうかではなく 0 と比較する。
        int count = circle_intersections(a, r, b, s).count;
        std::cout << (count != 0 ? "Yes" : "No") << '\n';
    }
}
