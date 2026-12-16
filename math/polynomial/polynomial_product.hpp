#pragma once
#include <cassert>
#include <climits>
#include <vector>
#include "../convolution/convolution.hpp"

// 昇べき順の多項式列の積を法 998244353 で返す。係数は int, long または同じ法の ModInt。
// 空積は {1}、空配列の因子があれば空配列。それ以外は末尾の 0 も含めて 1 + Σ(|f|-1) 項（2^23 以下）。
// 本数 m <= INT_MAX、係数の総数を S として、時間 O(S log(S+2) log(m+2))、追加空間 O(S)。
template <class T = int>
std::vector<T> polynomial_product(const std::vector<std::vector<T>>& factors) {
    assert(factors.size() <= INT_MAX);
    if constexpr (requires { T::mod(); }) assert(T::mod() == 998244353);
    if (factors.empty()) return {1};
    for (const auto& f : factors)
        if (f.empty()) return {};
    if (factors.size() == 1) return convolution<T>(factors[0], {1});  // 1 本でも係数を正規化する。

    // 本数を半分ずつに分けると、各段で畳み込む係数の総数は S 以下。
    auto product = [&](auto&& self, int l, int r) -> std::vector<T> {
        if (r - l == 1) return factors[l];
        if (r - l == 2) return convolution(factors[l], factors[l + 1]);
        int mid = l + (r - l) / 2;
        return convolution(self(self, l, mid), self(self, mid, r));
    };
    return product(product, 0, int(factors.size()));
}
