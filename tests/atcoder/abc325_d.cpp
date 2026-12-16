#include "algorithm/interval_assignment.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> intervals(n);
    for (auto& [l, r] : intervals) {
        long d;
        std::cin >> l >> d;
        // 両端が整数で印字間隔は 1 以上なので、各時刻を切り捨てても条件を満たす。
        r = l + d + 1;
    }
    std::cout << interval_assignment(intervals).count << '\n';
}
