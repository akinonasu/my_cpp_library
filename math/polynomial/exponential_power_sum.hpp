#pragma once
#include <cassert>
#include <vector>

#include "../combination.hpp"
#include "interpolate_consecutive.hpp"

// Σ_{0 <= i < n} r^i i^d と、無限和を有理関数として r に代入した値。0^0 = 1。
// Mint は素数法 p の ModInt、0 <= d, d+1 < p, n >= 0。無限和では r != 1。
// 時間 O(d + log p + log(n+1))（無限和では n の項なし）、追加空間 O(d+1)。
namespace internal {

template <class Mint>
std::vector<Mint> exponential_power_prefix(Mint r, int d) {
    // 線形篩で i^d を作る。1 <= i <= d < p なので、未計算の印に 0 を使える。
    std::vector<Mint> s(d + 2);
    s[0] = (d == 0);
    s[1] = 1;
    std::vector<int> primes;
    for (int i = 2; i <= d; ++i) {
        if (s[i] == 0) {
            primes.push_back(i);
            s[i] = Mint(i).pow(d);
        }
        for (int p : primes) {
            if (long(i) * p > d) break;
            s[i * p] = s[i] * s[p];
            if (i % p == 0) break;
        }
    }

    Mint sum = 0, power = 1;
    for (auto& x : s) {
        Mint term = x * power;
        x = sum;
        sum += term;
        power *= r;
    }
    return s;
}

template <class Mint>
Mint exponential_power_constant(Mint r, const std::vector<Mint>& s) {
    // s[k] = C + r^k P(k)（deg P <= d）。シフト E に対し (E-r)^(d+1) で後半が消える。
    int m = int(s.size()) - 1;
    Combination<Mint> comb(m + 1);
    Mint value = 0;
    for (int k = 1; k <= m; ++k) value = comb.C(m, k) * s[k] - r * value;
    return value / (1 - r).pow(m);
}

} // namespace internal

template <class Mint>
Mint exponential_power_sum(Mint r, int d, long n) {
    assert(0 <= d && long(d) + 1 < Mint::mod() && n >= 0);
    if (n == 0) return 0;
    if (r == 0) return Mint(d == 0);
    auto s = internal::exponential_power_prefix(r, d);
    if (n <= d + 1) return s[n];
    if (r == 1) return interpolate_consecutive(s, Mint(n)); // 累積和自体が d+1 次以下

    Mint c = internal::exponential_power_constant(r, s);
    s.pop_back();
    Mint inv_r = r.inv(), power = 1;
    for (auto& x : s) {
        x = (x - c) * power;
        power *= inv_r;
    }
    return c + r.pow(n) * interpolate_consecutive(s, Mint(n));
}

template <class Mint>
Mint exponential_power_sum_limit(Mint r, int d) {
    assert(0 <= d && long(d) + 1 < Mint::mod() && r != 1);
    if (r == 0) return Mint(d == 0);
    return internal::exponential_power_constant(r, internal::exponential_power_prefix(r, d));
}
