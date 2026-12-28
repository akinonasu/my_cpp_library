#include "utility/range_util.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());
    while (q--) {
        long b;
        int k;
        std::cin >> b >> k;
        // 半径 r の閉区間に k 点以上ある最小の r を求める。
        long lo = -1, hi = 200000000;
        while (hi - lo > 1) {
            long mid = (lo + hi) / 2;
            int count = range_closed(a, b - mid, b + mid).count();
            if (count >= k) hi = mid;
            else lo = mid;
        }
        std::cout << hi << '\n';
    }
}
