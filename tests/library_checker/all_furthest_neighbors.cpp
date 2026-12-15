#include "geometry/all_furthest_neighbors.hpp"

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
        std::vector<Point> hull(n);
        for (auto& p : hull) std::cin >> p.x >> p.y;
        auto f = all_furthest_neighbors(hull);
        for (int i = 0; i < n; ++i) std::cout << f[i] << (i + 1 == n ? '\n' : ' ');
    }
}
