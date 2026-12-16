#include "graph/tree_diameter.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    long total = 0;
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        long c;
        std::cin >> a >> b >> c;
        g[a - 1].emplace_back(b - 1, c);
        g[b - 1].emplace_back(a - 1, c);
        total += c;
    }

    // 始点と終点を結ぶパス上の辺だけは往復せずに済む。直径の両端を選ぶと最も短くなる。
    std::cout << 2 * total - tree_diameter(g).length << '\n';
}
