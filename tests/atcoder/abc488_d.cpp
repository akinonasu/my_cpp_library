#include "graph/functional_graph.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    FunctionalGraph g(n);
    for (int v = 0; v < n; ++v) {
        int p;
        std::cin >> p;
        g.add_edge(v, p - 1);
    }
    g.build();

    // 一度合流すると離れない。n 歩後は全員が閉路上にいて、別の部屋からはもう合流できない。
    std::vector<int> count(n);
    long ans = 0;
    for (int v = 0; v < n; ++v) {
        int room = g.jump(v, n);
        ans += count[room]++;
    }
    std::cout << ans << '\n';
}
