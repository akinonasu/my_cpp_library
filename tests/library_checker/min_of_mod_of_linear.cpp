#include "math/count_mod_less.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long n, m, a, b;
        std::cin >> n >> m >> a >> b;
        // x = 0 で剰余は b。剰余が mid 以下の項が存在する最小の mid を求める。
        long lo = 0, hi = b;
        while (lo < hi) {
            long mid = (lo + hi) / 2;
            if (count_mod_less(n, m, a, b, mid + 1))
                hi = mid;
            else
                lo = mid + 1;
        }
        std::cout << lo << '\n';
    }
}
