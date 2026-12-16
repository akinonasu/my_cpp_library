#include "grid_graph/connected_components.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid grid(rows);

    // 赤いマスを壁とし、緑のマスだけに連結成分の番号を付ける。
    auto components = grid_components(grid, '.');
    auto red = grid.find_all('.');
    long total = 0;
    for (auto p : red) {
        // 同じ成分に複数の方向から接していても、つながる成分として数えるのは 1 回。
        std::set<int> ids;
        for (auto q : grid.adj(p)) {
            int id = components.id[q];
            if (id != -1) ids.insert(id);
        }
        total += components.count() + 1 - int(ids.size());
    }
    std::cout << mint(total) / int(red.size()) << '\n';
}
