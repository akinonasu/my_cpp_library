#include "algorithm/lis.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, n;
    std::cin >> h >> w >> n;
    std::vector<std::pair<int, int>> coins(n);
    for (auto& [r, c] : coins) std::cin >> r >> c;

    // 同じ行では左から右に拾える。列も同じでよいので、最長非減少部分列を復元する。
    std::sort(coins.begin(), coins.end());
    std::vector<int> columns(n);
    for (int i = 0; i < n; ++i) columns[i] = coins[i].second;
    auto ids = lis_restore(columns, false);

    int row = 1, col = 1;
    std::string path;
    auto move_to = [&](int r, int c) {
        path.append(r - row, 'D');
        path.append(c - col, 'R');
        row = r;
        col = c;
    };
    for (int i : ids) move_to(coins[i].first, coins[i].second);
    move_to(h, w);
    std::cout << ids.size() << '\n' << path << '\n';
}
