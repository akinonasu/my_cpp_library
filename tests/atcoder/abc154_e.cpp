#include "algorithm/digit_dp.hpp"

#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::string n;
    int k;
    std::cin >> n >> k;

    // 状態は 0 以外の桁の個数。K 個を超えたら以降は数えない。
    auto step = [k](int count, int digit) {
        count += digit != 0;
        return count <= k ? count : -1;
    };
    auto counts = digit_dp(n, k + 1, 0, step);

    // digit_dp の上端 N は含まれないため、N 自身は別に判定する。
    int nonzero = int(n.size()) - std::count(n.begin(), n.end(), '0');
    std::cout << counts[k] + (nonzero == k) << '\n';
}
