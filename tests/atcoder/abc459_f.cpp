#include "algorithm/nondecreasing_right_transfers.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<long> a(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> a[i];
            // 隣への移動はそのままに、狭義増加の条件を非減少に変える。
            a[i] -= i;
        }
        // この問題では最小回数が 2^63 未満と保証される。
        std::cout << long(nondecreasing_right_transfers(a).first) << '\n';
    }
}
