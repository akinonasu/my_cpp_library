#include "grid_graph/grid_base.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);

    // adj は盤内の上下左右だけを返す。黒マスがなければ条件を満たす。
    for (auto p : g.find_all('#')) {
        int count = 0;
        for (auto q : g.adj(p)) count += g[q] == '#';
        if (count != 2 && count != 4) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
}
