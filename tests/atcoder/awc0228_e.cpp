#include "algorithm/interval_tiling.hpp"
#include "geometry/count_orthogonal_intersections.hpp"

#include <array>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::map<long, std::vector<std::pair<long, long>>> rows, cols;
    for (int i = 0; i < n; ++i) {
        int t;
        long c, l, r;
        std::cin >> t >> c >> l >> r;
        (t == 1 ? rows : cols)[c].emplace_back(l, r);
    }

    // 同じ行・列の重複を先に除く。区間は両端を含む。
    long ans = 0;
    std::vector<std::array<long, 3>> horizontal, vertical;
    for (auto& [y, intervals] : rows) {
        for (auto [l, r] : merge_intervals(std::move(intervals))) {
            horizontal.push_back({l, r, y});
            ans += r - l + 1;
        }
    }
    for (auto& [x, intervals] : cols) {
        for (auto [l, r] : merge_intervals(std::move(intervals))) {
            vertical.push_back({x, l, r});
            ans += r - l + 1;
        }
    }

    // 横と縦の両方で塗ったマスを一度だけ引く。
    std::cout << ans - count_orthogonal_intersections(horizontal, vertical) << '\n';
}
