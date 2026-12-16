#include "graph/bipartite_coloring.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(m);
    for (int& x : a) std::cin >> x;

    // X の各位置を頂点にし、異なる値を入れる 2 頂点を辺で結ぶ。2 色がそのまま 0 と 1 に対応する。
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int b;
        std::cin >> b;
        g[a[i] - 1].push_back(b - 1);
        g[b - 1].push_back(a[i] - 1);
    }
    std::cout << (bipartite_coloring(g).first ? "Yes" : "No") << '\n';
}
