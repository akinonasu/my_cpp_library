#pragma once
#include <bit>
#include <cassert>
#include <limits>
#include <vector>
#include "../convolution/subset_convolution.hpp"

// 集合冪級数の対数。添字は集合のビットマスク、積は部分集合畳み込み。空集合の係数は 0 を返す。
// 長さは int に収まる 2^n、a[0] = 1。T は可換環で T{} が 0、途中の和・差・積も T に収まること。
// 除算は不要。時間 O((n+1)^2 2^n)、追加空間 O((n+1) 2^n)。
template <class T>
std::vector<T> set_power_series_log(const std::vector<T>& a) {
    assert(std::has_single_bit(a.size()) && a.size() <= std::numeric_limits<int>::max());
    assert(a[0] == T(1));
    int size = int(a.size());
    std::vector<T> log(size), inv{T(1)};
    for (int bit = 1; bit < size; bit *= 2) {
        // 新しい変数 x は x² = 0。低位を f、高位を g とすると log(f + xg) = log(f) + xg/f。
        std::vector<T> g(a.begin() + bit, a.begin() + 2 * bit);
        auto high = subset_convolution(inv, g);
        for (int i = 0; i < bit; ++i) log[bit + i] = high[i];
        if (2 * bit == size) break;

        // 次の変数を加えるために (f + xg)⁻¹ = (1 - xg/f)/f も更新する。
        auto correction = subset_convolution(inv, high);
        inv.resize(2 * bit);
        for (int i = 0; i < bit; ++i) inv[bit + i] -= correction[i];
    }
    return log;
}
