#pragma once
#include <cassert>
#include <numeric>
#include "../prime/prime.hpp"

// a^k ≡ 1 (mod m) を満たす最小の正整数 k。m > 0。解なしは -1、m = 1 なら 1。
// m と φ(m) の素因数分解に加え時間 O(log²(m+1))、追加空間 O(log(m+1))。
inline long multiplicative_order(long a, long m) {
    assert(m > 0);
    a %= m;
    if (a < 0) a += m;
    if (m == 1 || a == 1) return 1;
    if (std::gcd(a, m) != 1) return -1;

    // 位数は φ(m) の約数。位数の倍数である限り、素因数を一つずつ取り除く。
    long order = prime::totient(m);
    for (auto [p, e] : prime::factorize(order)) {
        for (int i = 0; i < e; ++i) {
            if (prime::pow_mod(a, order / p, m) != 1) break;
            order /= p;
        }
    }
    return order;
}
