#include "graph/warshall_floyd.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    int hub = n;
    DynamicFloydWarshall<long> fw(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long c;
        std::cin >> a >> b >> c;
        fw.add_edge(a - 1, b - 1, c);
    }

    // 空港のある街から共通のハブへ T、ハブから各空港へ 0 の有向辺を張る。
    int k;
    long t;
    std::cin >> k >> t;
    for (int i = 0; i < k; ++i) {
        int d;
        std::cin >> d;
        fw.add_edge(d - 1, hub, t, true);
        fw.add_edge(hub, d - 1, 0, true);
    }
    fw.build();

    // 初期構築後は辺を 1 本追加するたびに O(N^2) で全点対の距離を更新する。
    int q;
    std::cin >> q;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x, y;
            long cost;
            std::cin >> x >> y >> cost;
            fw.update(x - 1, y - 1, cost);
        } else if (type == 2) {
            int x;
            std::cin >> x;
            fw.update(x - 1, hub, t, true);
            fw.update(hub, x - 1, 0, true);
        } else {
            // 街同士の距離は対称。ハブと到達不能な組は合計に含めない。
            long sum = 0;
            for (int i = 0; i < n; ++i) {
                for (int j = i + 1; j < n; ++j) {
                    if (fw.is_reachable(i, j)) sum += fw.dist(i, j);
                }
            }
            std::cout << 2 * sum << '\n';
        }
    }
}
