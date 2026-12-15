#pragma once
#include <cassert>
#include "prime.hpp"

// a ↑↑ h を mod で割った余り。a, h >= 0、mod > 0。高さ 0 の値と 0^0 は 1。
// φ を繰り返し適用する各段の素因数分解に加え、時間 O(log²(mod+1))、追加空間 O(log(mod+1))。
inline int tetration_mod(int a, int h, int mod) {
    assert(a >= 0 && h >= 0 && mod > 0);
    if (mod == 1) return 0;
    if (h == 0 || a == 1) return 1;
    if (a == 0) return 1 - h % 2;
    if (h == 1) return a % mod;

    int phi = int(prime::totient(mod));
    long e = tetration_mod(a, h - 1, phi);

    // 真の指数が φ(mod) 以上かを判定。a^x >= t は x >= ceil(log_a(t)) と同値。
    int t = phi;
    for (int i = 0; i < h - 1 && t > 1; ++i) {
        int need = 0;
        for (long x = 1; x < t; x *= a) ++need;
        t = need;
    }
    // 共通素因子の冪を消せるだけの指数を残す。小さい指数はそのまま使う。
    if (t <= 1) e += phi;
    return int(prime::pow_mod(a, e, mod));
}
