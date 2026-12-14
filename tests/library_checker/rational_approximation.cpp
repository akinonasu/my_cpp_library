#include "math/stern_brocot_tree.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long n, x, y;
        std::cin >> n >> x >> y;
        // 分子・分母の両方を n 以下に制限する。交差積は最大 10^18 で long に収まる。
        auto compare = [&](long p, long q) { return p * y - q * x; };
        auto [lo, hi] = stern_brocot_search(n, compare, n);
        std::cout << lo.first << ' ' << lo.second << ' ' << hi.first << ' ' << hi.second << '\n';
    }
}
