#include "graph/functional_graph.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    FunctionalGraph g(n);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        g.add_edge(i, x - 1);
    }
    g.build();

    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    // 位置 i の値は、参照先を K 回たどった位置の初期値。
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << a[g.jump(i, k)];
    }
    std::cout << '\n';
}
