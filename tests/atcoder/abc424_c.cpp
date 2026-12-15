#include "graph/bfs.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    std::vector<int> starts;
    for (int i = 0; i < n; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (a == 0) {
            starts.push_back(i);
        } else {
            // どちらか一方を覚えればよいので、両方の前提スキルから i へ辺を張る。
            g[a - 1].push_back(i);
            g[b - 1].push_back(i);
        }
    }

    // 習得済みのスキルは距離 0、最後まで覚えられないスキルは -1。
    auto dist = bfs(g, starts);
    std::cout << n - std::count(dist.begin(), dist.end(), -1) << '\n';
}
