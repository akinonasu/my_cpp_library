#include "geometry/segment_distance.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    Point p;
    int n;
    std::cin >> p.x >> p.y >> n;
    std::vector<Point> v(n);
    for (auto& q : v) std::cin >> q.x >> q.y;

    // 最後の頂点から最初の頂点へ戻る辺も含め、周上までの最短距離を調べる。
    long double ans = std::numeric_limits<long double>::infinity();
    for (int i = 0; i < n; ++i) ans = std::min(ans, point_segment_distance(p, v[i], v[(i + 1) % n]));
    std::cout << std::fixed << std::setprecision(15) << ans << '\n';
}
