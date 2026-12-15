#pragma once
#include <array>
#include <cstdint>

namespace internal {
template <int bits, bool use_table = true>
std::uint64_t nim_multiply(std::uint64_t a, std::uint64_t b) {
    if constexpr (bits == 1) {
        return a & b;
    } else if constexpr (bits == 8 && use_table) {
        // 8 ビットまでの積は初回だけ同じ漸化式で求める。
        static const auto table = [] {
            std::array<std::array<std::uint8_t, 256>, 256> t{};
            for (int i = 0; i < 256; ++i) {
                for (int j = 0; j <= i; ++j) t[i][j] = t[j][i] = nim_multiply<8, false>(i, j);
            }
            return t;
        }();
        return table[a][b];
    } else {
        // x = 2^k とおく。Nim 積では x² = x ⊕ (x/2) なので、上下 k ビットに分けて計算できる。
        constexpr int k = bits / 2;
        constexpr std::uint64_t x = std::uint64_t(1) << k;
        auto a0 = a & (x - 1), a1 = a >> k;
        auto b0 = b & (x - 1), b1 = b >> k;
        auto p = nim_multiply<k>(a0, b0), q = nim_multiply<k>(a1, b1);
        auto high = nim_multiply<k>(a0 ^ a1, b0 ^ b1) ^ p;
        auto low = p ^ nim_multiply<k>(q, x / 2);
        return (high << k) ^ low;
    }
}
} // namespace internal

// 非負整数 2 個の Nim 積。64 ビット全域に対応し、Nim 和は XOR。
// 64 ビット固定で時間・追加空間とも O(1)。初回に 64 KiB の表を構築する。
inline std::uint64_t nim_product(std::uint64_t a, std::uint64_t b) {
    return internal::nim_multiply<64>(a, b);
}
