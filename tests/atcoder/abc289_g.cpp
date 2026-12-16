#include "data_structure/li_chao_tree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> b(n), c(m);
    for (long& x : b) std::cin >> x;
    for (long& x : c) std::cin >> x;

    // 購買意欲の上位 k 人が買える最高価格は x + b[n-k]。売上の符号を反転して最小値を取る。
    std::sort(b.begin(), b.end());
    LiChaoTree lines(c);
    for (int k = 1; k <= n; ++k) lines.add_line(-k, -k * b[n - k]);
    for (int j = 0; j < m; ++j) {
        if (j) std::cout << ' ';
        std::cout << -lines.query(c[j]).second;
    }
    std::cout << '\n';
}
