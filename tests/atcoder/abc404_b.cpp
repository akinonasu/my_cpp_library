#include "grid_graph/grid_base.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::string> s(n), t(n);
    for (auto& row : s) std::cin >> row;
    for (auto& row : t) std::cin >> row;
    Grid g(s);

    // 塗り替えは回転後にまとめられる。4 回転で元に戻るので、向きごとに不一致を数える。
    int ans = n * n;
    for (int turns = 0; turns < 4; ++turns) {
        if (turns > 0) g = g.rotate_cw();
        int cost = turns;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (g(r, c) != t[r][c]) ++cost;
            }
        }
        ans = std::min(ans, cost);
    }
    std::cout << ans << '\n';
}
