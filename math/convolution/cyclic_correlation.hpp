#pragma once
#include <algorithm>
#include <cassert>
#include <type_traits>
#include <vector>
#include "convolution.hpp"

// a を左に s 個巡回シフトしたときの内積 c[s] = Σ_i a[(i+s)%n] b[i] を法 998244353 で返す。
// a, b は同じ長さ n <= 2^22 で、要素は int, long または同じ法の ModInt。空なら空配列。
// n は 2 冪でなくてよい。時間 O(n log(n+1))、追加空間 O(n)。
template <class T = int>
std::vector<T> cyclic_correlation(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size() && a.size() <= (1 << 22));
    if (a.empty()) return {};
    int n = int(a.size());

    // b[i] を次数 (-i) mod n に置くと、a[j] b[i] は次数 j-i と合同な位置に現れる。
    // 積の次数は最大 2n-2 なので、n 以上の項を一度だけ折り返せばよい。
    auto reversed = b;
    std::reverse(reversed.begin() + 1, reversed.end());
    auto c = convolution(a, reversed);
    for (int s = 0; s < n - 1; ++s) {
        c[s] += c[n + s];
        if constexpr (std::is_integral_v<T>) {
            if (c[s] >= 998244353) c[s] -= 998244353;
        }
    }
    c.resize(n);
    return c;
}
