#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>

// x² ≡ a (mod p) の最小の非負解。解がなければ -1。p は long に収まる素数。
// Tonelli–Shanks 法。奇素数 p で p-1 = 2^s q（q は奇数）、最小の平方非剰余を z とすると
// 時間 O(z log p + s²)、追加空間 O(1)。積は符号付き 128 bit で求める。
inline long mod_sqrt(long a, long p) {
    assert(p >= 2);
    a %= p;
    if (a < 0) a += p;
    if (p == 2 || a == 0) return a;

    auto mul = [&](long x, long y) { return long(__int128_t(x) * y % p); };
    auto power = [&](long x, long e) {
        long y = 1;
        for (; e; e >>= 1) {
            if (e & 1) y = mul(y, x);
            x = mul(x, x);
        }
        return y;
    };

    int s = std::countr_zero(static_cast<unsigned long>(p - 1));
    long q = (p - 1) >> s;
    long t = power(a, q);
    if (power(t, 1L << (s - 1)) != 1) return -1;
    long x = power(a, (q + 1) / 2);
    if (t == 1) return std::min(x, p - x);

    long z = 2;
    while (power(z, (p - 1) / 2) == 1) ++z;
    long c = power(z, q);
    // x² = a t。c の位数は 2^s、t の位数はそれ未満。更新で t の位数を下げる。
    while (t != 1) {
        int i = 0;
        for (long u = t; u != 1; u = mul(u, u)) ++i;
        long b = power(c, 1L << (s - i - 1));
        x = mul(x, b);
        c = mul(b, b);
        t = mul(t, c);
        s = i;
    }
    return std::min(x, p - x);
}
