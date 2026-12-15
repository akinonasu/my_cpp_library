#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"
#include "multipoint_evaluation.hpp"

// 昇べき順の f を法 998244353 で Newton 基底に変換し、f(x) = Σ b[i] ∏_{j<i}(x-p[j]) の b を返す。
// n = |f| = |p| <= 2^22。節点の重複可。末尾の 0 も含めて n 項を返し、n = 0 なら空列。
// 時間 O(n log²(n+2))、追加空間 O(n log(n+2))。
inline std::vector<int> monomial_to_newton(const std::vector<int>& f, const std::vector<int>& p) {
    assert(f.size() == p.size() && f.size() <= (1 << 22));
    if (f.empty()) return {};

    // 積木の葉を入力順に並べるため末尾に 0 を補う。高次の基底の係数は 0 のまま。
    int n = int(std::bit_ceil(f.size()));
    auto x = p;
    x.resize(n);
    auto tree = internal::multipoint::product_tree(x);
    const auto& product = tree[1];

    // P_r = ∏_{j<r}(x-p[j]) とおく。b[i] は f/P_{i+1} を無限遠で展開したときの x^(-1) の係数。
    // 区間 [l,r) で h[i] = [x^(i-r)] f/P_r (l <= i < r) を持ち、葉まで降ろす。
    auto inv = fps_inv({product.rbegin(), product.rend()}, int(f.size()));
    auto h = convolution(std::vector<int>(f.rbegin(), f.rend()), inv);
    h.resize(f.size());
    std::reverse(h.begin(), h.end());
    h.resize(n);
    for (int width = n; width > 1; width /= 2) {
        int m = width / 2;
        for (int l = 0; l < int(f.size()); l += width) {
            // 右半分はそのまま。左半分は P_r/P_{l+m} を掛けた積の中央 m 項で更新する。
            int right = 2 * ((n + l) / width) + 1;
            auto a = convolution(std::vector<int>(h.begin() + l, h.begin() + l + width), tree[right]);
            std::copy_n(a.begin() + m, m, h.begin() + l);
        }
    }
    h.resize(f.size());
    return h;
}
