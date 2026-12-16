#include "graph/time_dependent_dijkstra.hpp"
#include "math/kth_root_integer.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Road {
    long c, d, root;
};

long earliest_arrival(long t, const Road& e) {
    // x = 出発時刻 + 1 とすると、切り捨て前の x + d/x は √d まで減少し、以降は増加する。
    // x >= t+1 の範囲で √d の両隣を調べれば、切り捨て後も最小の到着時刻が得られる。
    long x = std::max(t + 1, e.root);
    return e.c - 1 + std::min(x + e.d / x, x + 1 + e.d / (x + 1));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, Road>>> g(n);
    while (m--) {
        int a, b;
        long c, d;
        std::cin >> a >> b >> c >> d;
        --a;
        --b;
        Road road{c, d, long(kth_root_integer(d))};
        g[a].push_back({b, road});
        g[b].push_back({a, road});
    }

    auto dist = time_dependent_dijkstra(g, 0, earliest_arrival);
    std::cout << dist[n - 1] << '\n';
}
