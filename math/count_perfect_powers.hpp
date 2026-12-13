#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <limits>

#include "kth_root_integer.hpp"

// [2, n] の相異なる完全累乗数 a^k (a >= 2, k >= 2) の個数。
inline std::uint64_t count_perfect_powers(std::uint64_t n) {
    if (n < 4) return 0;

    const int max_k = static_cast<int>(std::bit_width(n)) - 1;
    std::array<std::uint64_t, std::numeric_limits<std::uint64_t>::digits> exact{};
    std::uint64_t total = 0;
    for (int k = max_k; k >= 2; --k) {
        // k 乗数のうち、最大の指数が k の真の倍数のものを除く。
        exact[k] = kth_root_integer(n, k) - 1;
        for (int j = 2 * k; j <= max_k; j += k)
            exact[k] -= exact[j];
        total += exact[k];
    }
    return total;
}
