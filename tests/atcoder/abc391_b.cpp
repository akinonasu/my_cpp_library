#include "grid_graph/grid_base.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::string> board(n), pattern(m);
    for (auto& row : board) std::cin >> row;
    for (auto& row : pattern) std::cin >> row;
    Grid s(board), t(pattern);

    // [r, r+m) × [c, c+m) を切り出して比較し、一致した左上の座標を 1 始まりに戻す。
    for (int r = 0; r + m <= n; ++r) {
        for (int c = 0; c + m <= n; ++c) {
            if (s.subgrid(r, c, r + m, c + m) == t) {
                std::cout << r + 1 << ' ' << c + 1 << '\n';
                return 0;
            }
        }
    }
}
