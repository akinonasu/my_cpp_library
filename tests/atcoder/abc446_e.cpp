#include "graph/bfs.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m, a, b;
    std::cin >> m >> a >> b;

    // 連続 2 項の余り (x, y) を x * m + y で表し、遷移の逆向きに辺を張る。
    std::vector<std::vector<int>> rev(m * m);
    for (int x = 0; x < m; ++x) {
        for (int y = 0; y < m; ++y) {
            int z = (a * y + b * x) % m;
            rev[y * m + z].push_back(x * m + y);
        }
    }

    // (0, y) から逆にたどれない初期状態だけが、どの項にも M の倍数を含まない。
    std::vector<int> starts(m);
    std::iota(starts.begin(), starts.end(), 0);
    auto dist = bfs(rev, starts);
    std::cout << std::count(dist.begin(), dist.end(), -1) << '\n';
}
