#include "grid_graph/sparse_grid_components.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> stones(n);
    for (auto& [x, y] : stones) {
        std::cin >> x >> y;
        ++x;
        ++y;
    }

    // [-1, 200001] の各軸を 1 ずらす。石のない外周はすべて元の (-1, -1) とつながる。
    constexpr int side = 200'003;
    long ans = 0;
    for (auto [area, boundary] : sparse_grid_components(side, side, stones)) {
        if (!boundary) ans += long(area);
    }
    std::cout << ans << '\n';
}
