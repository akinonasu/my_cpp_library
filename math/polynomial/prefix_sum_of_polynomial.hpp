#pragma once
#include <cassert>
#include <vector>
#include "../combination.hpp"
#include "../convolution/convolution.hpp"
#include "../modint.hpp"
#include "formal_power_series.hpp"

// f の係数 n 個から g(k) = Σ_{0 <= i < k} f(i) の係数 n+1 個を昇べき順で返す。空なら {0}。
// 法は 998244353。係数は int, long または同じ法の ModInt。n <= 2^22。
// 時間 O(n log(n+1))、追加空間 O(n+1)。
template <class T = int>
std::vector<T> prefix_sum_of_polynomial(const std::vector<T>& f) {
    assert(f.size() <= (1 << 22));
    if constexpr (requires { T::mod(); }) assert(T::mod() == mint::mod());
    int n = int(f.size());
    if (!n) return {T(0)};

    // g(x+1)-g(x) = f(x) を (i+1)! g[i+1] について解く。
    // 係数を逆順にすると i! f[i] は (i+1)! g[i+1] と (exp(x)-1)/x の畳み込み。
    Combination<mint> comb(n + 1);
    std::vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        mint x;
        if constexpr (requires { f[i].val(); })
            x = f[i].val();
        else
            x = f[i];
        a[n - 1 - i] = int((comb.fact(i) * x).val());
        b[i] = int(comb.inv_fact(i + 1).val());
    }
    auto c = convolution(a, fps_inv(b, n));
    std::vector<T> g(n + 1);
    for (int i = 1; i <= n; ++i) g[i] = T((comb.inv_fact(i) * c[n - i]).val());
    return g;
}
