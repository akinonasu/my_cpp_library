#include "grid_graph/dijkstra.hpp"
#include "grid_graph/grid_base.hpp"

#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    int h, w;
    long t;
    std::cin >> h >> w >> t;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);
    auto start = g.find('S');
    auto goal = g.find('G');

    // 壁を必ず 1 回は通り、最後に白マスのゴールへ入るので、壁のコストが t なら間に合わない。
    long ok = 1, ng = t;
    while (ng - ok > 1) {
        long x = std::midpoint(ok, ng);
        auto cost = [&](int, int, int nr, int nc) { return g(nr, nc) == '#' ? x : 1L; };
        auto dist = grid_dijkstra(g, start, cost);
        (dist[goal] <= t ? ok : ng) = x;
    }
    std::cout << ok << '\n';
}
