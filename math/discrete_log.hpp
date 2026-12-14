#pragma once
#include <cassert>
#include <cstdint>
#include <numeric>
#include <unordered_map>

// a^x ≡ b (mod m) を満たす最小の非負整数 x。解なしは -1。m > 0、0^0 = 1。
// 合成数の法や gcd(a, m) != 1 にも対応。積は符号付き 128 bit で計算する。
// 拡張 BSGS。期待時間・追加空間 O(√m)。法が大きい場合は表のメモリに注意。
inline long discrete_log(long a, long b, long m) {
    assert(m > 0);
    a %= m;
    b %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;
    auto mul = [&](long u, long v) { return long(__int128_t(u) * v % m); };

    // k * a^(x-shift) ≡ b (mod m)。指数 0 を調べた後、a の因子を 1 個取り出す。
    long k = 1 % m, shift = 0;
    while (k != b) {
        long d = std::gcd(a, m);
        if (d == 1) break;
        if (b % d != 0) return -1;
        m /= d;
        b /= d;
        k = mul(k, a / d);
        ++shift;
    }
    if (k == b) return shift;
    if (std::gcd(b, m) != 1) return -1;  // ここでは k も a も可逆。

    long w = 1;
    while (__int128_t(w) * w < m) w *= 2;
    std::unordered_map<long, long> baby;
    long step = 1;
    for (long j = 0; j < w; ++j) {
        if (j > 0 && step == 1) return -1;  // 周期を一巡した。
        if (mul(k, step) == b) return shift + j;
        baby[mul(b, step)] = j;
        step = mul(step, a);
    }

    // k * a^(iw) = b * a^j なら残りの指数は iw-j。小さい区間から調べる。
    for (long i = 1; i <= (m - 1) / w + 1; ++i) {
        k = mul(k, step);
        auto it = baby.find(k);
        if (it != baby.end()) return long(__int128_t(i) * w - it->second + shift);
    }
    return -1;
}
