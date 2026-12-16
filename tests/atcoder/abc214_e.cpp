#include "algorithm/interval_assignment.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<std::pair<long, long>> intervals(n);
        for (auto& [l, r] : intervals) {
            std::cin >> l >> r;
            ++r;  // 箱の番号の閉区間を半開区間に直す。
        }
        std::cout << (interval_assignment(intervals).count == n ? "Yes" : "No") << '\n';
    }
}
