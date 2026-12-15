#include "algorithm/digit_dp.hpp"

#include <iostream>
#include <numeric>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long l, r;
    std::cin >> l >> r;

    // 先頭の 0 は自動で飛ばされる。最初の数字を覚え、以降はそれ以上の数字を禁止する。
    auto step = [](int first, int digit) {
        if (first == 0) return digit;
        return digit < first ? first : -1;
    };
    auto counts = digit_dp_range(l, r + 1, 10, 0, step);
    std::cout << std::accumulate(counts.begin(), counts.end(), 0L) << '\n';
}
