#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<Point> p(n);
    for (auto& a : p) std::cin >> a.x >> a.y;

    // 左回りでも右回りでもよく、3 点が同一直線上にある場合だけ除く。
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) ans += orientation(p[i], p[j], p[k]) != 0;
        }
    }
    std::cout << ans << '\n';
}
