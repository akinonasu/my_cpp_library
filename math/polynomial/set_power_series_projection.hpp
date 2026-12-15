#pragma once
#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "../convolution/subset_convolution.hpp"

// 集合冪級数 s の各べきと w の内積を 0 乗から m-1 乗まで返す。積は部分集合畳み込み、s[0] は任意。
// s, w はビットマスク順で同じ長さ 2^n が int に収まり、m >= 0。T は可換環で T{} が 0、途中の和・差・積も収まること。
// 除算は不要。時間 O((n+1)^2 2^n + (n+1)m)、出力を除く追加空間 O((n+1) 2^n)。
template <class T>
std::vector<T> set_power_series_projection(const std::vector<T>& s, const std::vector<T>& w, int m) {
    assert(s.size() == w.size() && std::has_single_bit(s.size()));
    assert(s.size() <= std::numeric_limits<int>::max() && m >= 0);
    if (m == 0) return {};
    if (m == 1) return {w[0]};

    // w を補集合順にして、任意の f に対する内積を Σ d[k] f^(k)(s) の全集合の係数として保つ。
    std::vector<std::vector<T>> d;
    d.emplace_back(w.rbegin(), w.rend());
    for (int bit = int(s.size()) / 2; bit > 0; bit /= 2) {
        // 最上位の変数 x を消す。s = a + xb, d[k] = u + xv なら x の係数は
        // v f^(k)(a) + ub f^(k+1)(a)。次数 m 未満の f では m 階以上の微分は不要。
        std::vector<T> b(s.begin() + bit, s.begin() + 2 * bit), carry(bit);
        for (int k = 0; k < int(d.size()); ++k) {
            for (int i = 0; i < bit; ++i) carry[i] += d[k][bit + i];
            d[k].resize(bit);
            d[k].swap(carry);
            if (k + 1 < m) carry = subset_convolution(carry, b);
        }
        if (int(d.size()) < m) d.push_back(std::move(carry));
    }

    // f = 1 から順に x を掛ける。(x f)^(k) = x f^(k) + k f^(k-1) なので重みを低階から更新する。
    int h = int(d.size());
    std::vector<T> c(h + 1), ans(m);
    for (int k = 0; k < h; ++k) c[k] = d[k][0];
    ans[0] = c[0];
    for (int i = 1; i < m; ++i) {
        for (int k = 0; k < h && k < m - i; ++k) c[k] = s[0] * c[k] + T(k + 1) * c[k + 1];
        ans[i] = c[0];
    }
    return ans;
}
