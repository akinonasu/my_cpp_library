#include "algorithm/inversion_num.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<long> sum(n + 1);
    for (int i = 0; i < n; ++i) {
        long x;
        std::cin >> x;
        sum[i + 1] = sum[i] + x - k;
    }
    // 平均が k 未満の区間数は累積和の狭義転倒数。同値は引かない。
    std::cout << long(n) * (n + 1) / 2 - inversion_number(sum) << '\n';
}
