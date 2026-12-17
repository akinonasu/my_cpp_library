#include "graph/bipartite_independent_set.hpp"

#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, a, b;
    std::cin >> n >> a >> b;
    std::vector<std::string> s(n);
    for (auto& row : s) std::cin >> row;

    // 移動量を最大公約数で割ると少なくとも一方は奇数。両方奇数なら行、片方だけなら行と列の和の偶奇が変わる。
    int d = std::gcd(a, b);
    bool both_odd = a / d % 2 && b / d % 2;
    std::vector<std::pair<int, int>> left, right;
    std::vector<std::vector<int>> id(n, std::vector<int>(n, -1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (s[i][j] == '#') continue;
            int color = (i / d + (both_odd ? 0 : j / d)) % 2;
            if (color == 0) {
                left.emplace_back(i, j);
            } else {
                id[i][j] = int(right.size());
                right.emplace_back(i, j);
            }
        }
    }

    // 同時に選べないマス同士を結ぶ。A = 0 や A = B で生じる多重辺はそのままでよい。
    int dr[] = {a, a, -a, -a, b, b, -b, -b};
    int dc[] = {b, -b, b, -b, a, -a, a, -a};
    std::vector<std::vector<int>> g(left.size());
    for (int u = 0; u < int(left.size()); ++u) {
        auto [i, j] = left[u];
        for (int k = 0; k < 8; ++k) {
            int r = i + dr[k], c = j + dc[k];
            if (0 <= r && r < n && 0 <= c && c < n && id[r][c] != -1) g[u].push_back(id[r][c]);
        }
    }

    auto [l, r] = bipartite_independent_set(g, int(right.size()));
    for (int u : l) s[left[u].first][left[u].second] = 'o';
    for (int v : r) s[right[v].first][right[v].second] = 'o';
    for (const auto& row : s) std::cout << row << '\n';
}
