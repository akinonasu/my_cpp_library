#include "algorithm/coordinate_compress.hpp"
#include "graph/dijkstra.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long m;
    std::cin >> n >> m;
    std::vector<long> pos(2 * n);
    // 円周 M 上で -A[i] から B[j] まで時計回りに進む距離が (A[i]+B[j]) mod M。
    for (int i = 0; i < n; ++i) {
        long a;
        std::cin >> a;
        pos[i] = (m - a) % m;
    }
    for (int i = 0; i < n; ++i) std::cin >> pos[n + i];
    auto [id, xs] = coordinate_compress(pos);
    int k = int(xs.size());
    std::vector<std::vector<std::pair<int, long>>> g(k);
    for (int i = 0; i < k; ++i) {
        int j = (i + 1) % k;
        long gap = j == 0 ? m - xs[i] + xs[0] : xs[j] - xs[i];
        g[i].emplace_back(j, gap);
    }
    // B[i] でいったん町 i に到着したら、次は -A[i] から出発できる。
    for (int i = 0; i < n; ++i) g[id[n + i]].emplace_back(id[i], 0);
    std::cout << dijkstra(g, id[0])[id[2 * n - 1]] << '\n';
}
