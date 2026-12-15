#pragma once
#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "../convolution/subset_convolution.hpp"

// 多項式 f に集合冪級数 s を代入する。f は昇べき順で空なら零多項式、s は集合のビットマスク順で s[0] は任意。
// 長さ m = f.size(), 2^n = s.size() は int に収まること。T は可換環で T{} が 0、途中の和・差・積も T に収まること。
// 除算は不要。時間 O((n+1)m + (n+1)^2 2^n)、追加空間 O((n+1) 2^n)。
template <class T>
std::vector<T> set_power_series_composition(const std::vector<T>& f, const std::vector<T>& s) {
    assert(std::has_single_bit(s.size()) && s.size() <= std::numeric_limits<int>::max());
    assert(f.size() <= std::numeric_limits<int>::max());
    int n = std::countr_zero(s.size()), m = int(f.size());

    // ホーナー法で s[0] における k 階微分を計算する。(x f)^(k) = x f^(k) + k f^(k-1)。
    std::vector<std::vector<T>> d(n + 1, std::vector<T>(1));
    for (int i = m - 1; i >= 0; --i) {
        for (int k = n; k > 0; --k) d[k][0] = s[0] * d[k][0] + T(k) * d[k - 1][0];
        d[0][0] = s[0] * d[0][0] + f[i];
    }

    // x² = 0 より f(a + xb) = f(a) + x b f'(a)。低い微分階数から更新すれば d[k+1] は更新前の値。
    for (int bit = 1; bit < int(s.size()); bit *= 2, --n) {
        std::vector<T> b(s.begin() + bit, s.begin() + 2 * bit);
        for (int k = 0; k < n; ++k) {
            if (k + 1 >= m) {
                d[k].resize(2 * bit); // これ以上微分すると 0。
                break;
            }
            auto high = subset_convolution(d[k + 1], b);
            d[k].insert(d[k].end(), high.begin(), high.end());
        }
    }
    return std::move(d[0]);
}
