// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/gcd_records/main.cpp
#include "math/lcm_at_most.hpp"
#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long m;
    std::cin >> n >> m;
    std::vector<long> b(n), c(n);
    for (auto& x : b) std::cin >> x;
    for (auto& x : c) std::cin >> x;
    constexpr long inf = std::numeric_limits<long>::max() / 4;
    // bit 0: 直前、bit 1: 2 つ前の記録を守ったか。
    std::array<long, 4> dp{0, inf, inf, inf};
    for (int i = 0; i < n; ++i) {
        bool bad_pair = i >= 1 && lcm_at_most(b[i - 1], b[i], m) == -1;
        bool bad_triple = i >= 2 && b[i - 1] % std::gcd(b[i - 2], b[i]) != 0;
        std::array<long, 4> next{inf, inf, inf, inf};
        for (int mask = 0; mask < 4; ++mask) {
            if (dp[mask] == inf) continue;
            int shifted = (mask & 1) << 1;
            next[shifted] = std::min(next[shifted], dp[mask] + c[i]);
            if (bad_pair && (mask & 1)) continue;
            if (bad_triple && mask == 3) continue;
            next[shifted | 1] = std::min(next[shifted | 1], dp[mask]);
        }
        dp = next;
    }
    std::cout << *std::min_element(dp.begin(), dp.end()) << '\n';
}
