#pragma once
#include <string_view>
#include <utility>
#include <vector>

namespace internal {
template <class F>
std::vector<std::pair<int, int>> lyndon_factorization_impl(int n, F at) {
    std::vector<std::pair<int, int>> ans;
    for (int l = 0; l < n;) {
        int j = l + 1, k = l;
        while (j < n) {
            const auto& a = at(k);
            const auto& b = at(j);
            if (b < a) break;
            k = a < b ? l : k + 1;
            ++j;
        }
        // [l, j) は長さ d の Lyndon 語の繰り返しと、その途中まで。完全な分だけ切り出す。
        int d = j - k;
        while (l <= k) {
            ans.emplace_back(l, l + d);
            l += d;
        }
    }
    return ans;
}
} // namespace internal

// Lyndon 分解（Duval 法）。空でない真の接尾辞のどれよりも辞書順で小さい語に分け、
// 因子が広義単調減少になる唯一の分解を半開区間 [l, r) の列で返す。空なら空列。
// 文字列は符号なしバイト順。長さ n は int に収まること。時間 O(n)、出力を除く追加空間 O(1)。
inline std::vector<std::pair<int, int>> lyndon_factorization(std::string_view s) {
    return internal::lyndon_factorization_impl(int(s.size()), [&](int i) { return static_cast<unsigned char>(s[i]); });
}

// 数列版。要素の < を用い、座標圧縮や番兵を必要としない。
template <class T>
std::vector<std::pair<int, int>> lyndon_factorization(const std::vector<T>& a) {
    return internal::lyndon_factorization_impl(int(a.size()), [&](int i) -> decltype(auto) { return a[i]; });
}
