#include "graph/cycle_detection.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m, w;
        std::cin >> n >> m;
        std::vector<std::pair<int, int>> roads(m);
        for (auto& [u, v] : roads) {
            std::cin >> u >> v;
            --u;
            --v;
        }
        std::cin >> w;
        std::vector<std::string> holiday(n);
        for (auto& s : holiday) std::cin >> s;

        // 都市と曜日を頂点にし、今日も翌日も休日になる移動だけを有向辺にする。
        CycleDetector g(n * w);
        auto add_moves = [&](int u, int v) {
            for (int d = 0; d < w; ++d) {
                int next = (d + 1) % w;
                if (holiday[u][d] == 'o' && holiday[v][next] == 'o') g.add_edge(u * w + d, v * w + next);
            }
        };
        for (int u = 0; u < n; ++u) add_moves(u, u);
        for (auto [u, v] : roads) {
            add_moves(u, v);
            add_moves(v, u);
        }
        // 閉路は必ず曜日 1 を通るので、そこを出発点にして何周でもできる。
        std::cout << (g.find_cycle().ok ? "Yes" : "No") << '\n';
    }
}
