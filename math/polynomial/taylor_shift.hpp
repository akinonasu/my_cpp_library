#pragma once
#include <cassert>
#include <vector>
#include "../convolution/convolution.hpp"

// f(x) = Σ a[i] x^i に対し f(x+c) の係数を同じ長さ・昇べき順で返す。空なら空配列。
// 法は 998244353。a の要素と c は int, long または同じ法の ModInt。
// 長さ n <= 2^22（畳み込み結果の長さ 2n-1 <= 2^23）。時間 O(n log(n+1))、追加空間 O(n)。
template <class T = int, class U = long>
std::vector<T> taylor_shift(const std::vector<T>& a, U c) {
    constexpr int mod = 998244353;
    assert(a.size() <= (1 << 22));
    if (a.empty()) return {};
    auto value = []<class V>(V v) {
        if constexpr (requires { v.val(); }) {
            assert(V::mod() == mod);
            return int(v.val());
        } else {
            int x = int(v % mod);
            return x < 0 ? x + mod : x;
        }
    };

    // x^k の係数は Σ_{i>=k} (a[i] i!) (c^(i-k) / (i-k)!) / k!。前半を反転して畳み込む。
    int n = int(a.size());
    std::vector<int> x(n), y(n);
    long fact = 1;
    for (int i = 0; i < n; ++i) {
        if (i) fact = fact * i % mod;
        x[n - 1 - i] = int(value(a[i]) * fact % mod);
    }
    long inv = 1;
    for (int e = mod - 2; e; e >>= 1) {
        if (e & 1) inv = inv * fact % mod;
        fact = fact * fact % mod;
    }
    y[n - 1] = int(inv);
    for (int i = n - 1; i > 0; --i) y[i - 1] = int(long(y[i]) * i % mod);
    long shift = value(c), power = 1;
    for (int& v : y) {
        v = int(v * power % mod);
        power = power * shift % mod;
    }
    auto z = convolution(x, y);
    std::vector<T> ans(n);
    for (int k = n - 1; k >= 0; --k) {
        ans[k] = T(z[n - 1 - k] * inv % mod);
        inv = inv * k % mod;
    }
    return ans;
}
