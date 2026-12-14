#include "math/composite_binomial.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, m;
    std::cin >> t >> m;
    // 全クエリで法が共通なので、素数冪ごとの表を一度だけ作る。m = 1 にも対応。
    CompositeBinomial comb(m);
    while (t--) {
        long n, k;
        std::cin >> n >> k;
        std::cout << comb.C(n, k) << '\n';
    }
}
