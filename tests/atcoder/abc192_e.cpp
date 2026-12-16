#include "graph/time_dependent_dijkstra.hpp"

#include <iostream>
#include <utility>
#include <vector>

struct Train {
    long travel, period;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, x, y;
    std::cin >> n >> m >> x >> y;
    std::vector<std::vector<std::pair<int, Train>>> g(n);
    while (m--) {
        int a, b;
        Train train;
        std::cin >> a >> b >> train.travel >> train.period;
        --a;
        --b;
        g[a].push_back({b, train});
        g[b].push_back({a, train});
    }

    auto dist = time_dependent_dijkstra(g, x - 1, [](long t, const Train& e) {
        // ちょうど発車時刻に着いた場合も乗れるので、t 以上の最小の周期の倍数に切り上げる。
        long departure = (t + e.period - 1) / e.period * e.period;
        return departure + e.travel;
    });
    std::cout << dist[y - 1] << '\n';
}
