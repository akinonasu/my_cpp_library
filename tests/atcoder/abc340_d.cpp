#include "graph/dijkstra.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    Dijkstra<long> d(n);
    for (int i = 0; i < n - 1; ++i) {
        long a, b;
        int x;
        std::cin >> a >> b >> x;
        // 2 通りの行動を、所要時間を重みとする有向辺にする。前のステージに戻る辺もある。
        d.add_edge(i, i + 1, a);
        d.add_edge(i, x - 1, b);
    }

    d.build(0);
    std::cout << d[n - 1] << '\n';
}
