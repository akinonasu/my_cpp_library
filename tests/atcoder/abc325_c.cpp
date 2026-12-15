#include "grid_graph/connected_components.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);

    // センサは '#' なので、空きマス '.' を壁として指定し、斜めも含む 8 近傍でつなぐ。
    std::cout << grid_components<8>(g, '.').count() << '\n';
}
