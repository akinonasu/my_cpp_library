#include "grid_graph/connected_components.hpp"

#include <algorithm>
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

    // 磁石に隣接するマスは入れるが出られない。残った '.' だけを連結成分に分ける。
    for (auto p : g.find_all('#')) {
        for (auto to : g.adj(p)) {
            if (g[to] == '.') g[to] = '!';
        }
    }
    auto cc = grid_components(g, [&](int r, int c) { return g(r, c) == '.'; });
    auto reach = cc.sizes;
    std::vector<int> last(cc.count(), -1);
    for (auto p : g.find_all('!')) {
        // 同じ成分が複数方向から接しても、このマスを加えるのは成分ごとに 1 回。
        for (auto to : g.adj(p)) {
            int id = cc.id[to];
            if (id == -1 || last[id] == g.id(p)) continue;
            last[id] = g.id(p);
            ++reach[id];
        }
    }
    int ans = 1;  // どの空きマスからも動けない場合でも、出発点には到達できる。
    for (int count : reach) ans = std::max(ans, count);
    std::cout << ans << '\n';
}
