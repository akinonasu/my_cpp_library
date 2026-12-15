#include "graph/bfs.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> from(m), to(m);
    std::vector<std::vector<int>> by_color(m);
    int start = 3 * m, goal = start + 1;
    std::vector<std::vector<std::pair<int, long>>> g(goal + 1);
    for (int i = 0; i < m; ++i) {
        int c;
        std::cin >> from[i] >> to[i] >> c;
        --from[i];
        --to[i];
        by_color[c - 1].push_back(i);
        // 頂点 i は道路 i を通った直後。道路を通るときだけコスト 1 を払う。
        if (from[i] == 0) g[start].emplace_back(i, 1);
        if (to[i] == n - 1) g[i].emplace_back(goal, 0);
    }

    // 色の昇順・降順で、自分より小さい色・大きい色の出辺をそれぞれ共有する。
    int next = m;
    for (int pass = 0; pass < 2; ++pass) {
        std::vector<int> head(n, -1);
        for (const auto& roads : by_color) {
            // 同じ色の道路は、すべての到着点を処理してから候補に加える。
            for (int i : roads) {
                int v = head[to[i]];
                if (v != -1) g[i].emplace_back(v, 0);
            }
            for (int i : roads) {
                int& v = head[from[i]];
                g[next].emplace_back(i, 1);
                if (v != -1) g[next].emplace_back(v, 0);
                v = next++;
            }
        }
        std::reverse(by_color.begin(), by_color.end());
    }
    std::cout << zero_one_bfs(g, start)[goal] << '\n';
}
