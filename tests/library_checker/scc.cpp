#include "graph/connectivity/scc.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    StronglyConnectedComponents g(n);
    while (m--) {
        int a, b;
        std::cin >> a >> b;
        g.add_edge(a, b);
    }
    const auto& groups = g.scc();
    std::cout << groups.size() << '\n';
    for (const auto& group : groups) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
