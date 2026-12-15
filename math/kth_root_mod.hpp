#pragma once
#include <cassert>
#include <numeric>
#include <unordered_map>
#include "ext_gcd.hpp"
#include "prime.hpp"

// x^k ≡ y (mod p) の非負解を 1 つ返す。解なしは -1。k >= 0、p は int に収まる素数、0^0 = 1。
// m = (p-1)/gcd(k,p-1)、d = gcd(k,m)。d = 1 なら時間 O(log p)、追加空間 O(1)。
// それ以外は d の素因数分解に加え、各素因数 q ごとに s = v_q(p-1)、最小の q 乗非剰余を z として
// 期待時間 O((z+s) log p + s√q)、追加空間 O(√q)。q² は p-1 の約数。
inline int kth_root_mod(long k, long y, int p) {
    assert(k >= 0 && p >= 2);
    y %= p;
    if (y < 0) y += p;
    if (k == 0) return y == 1 ? 1 : -1;
    if (y <= 1) return int(y);
    k %= p - 1;
    auto power = [p](long a, long e) { return prime::pow_mod(a, e, p); };
    long m = (p - 1) / std::gcd(k, p - 1);
    if (power(y, m) != 1) return -1;

    // y の位数は m の約数。k と m に共通する素因数の分だけ、先に u = q^e 乗根を取る。
    for (auto [q, count] : prime::factorize(std::gcd(k, m))) {
        long u = 1;
        while (k % q == 0) {
            k /= q;
            u *= q;
        }
        long t = p - 1;
        while (t % q == 0) t /= q;
        long n = (p - 1) / t / u; // p-1 = t * q^s、n = q^(s-e)
        long x = power(y, mod_inv(u, t));
        long h = power(x, u) * mod_inv(y, p) % p; // 誤差 x^u / y の位数は n の約数。
        if (h != 1) {
            long z = 2;
            while (power(z, (p - 1) / q) == 1) ++z;
            long g = power(z, t), w = power(z, (p - 1) / q); // 位数は順に q^s、q。
            std::unordered_map<long, int> baby;
            long step = 1;
            for (int i = 0; i * i < q; ++i) {
                baby[step] = i;
                step = step * w % p;
            }
            // h^(n/q) * w^j = 1 となる桁 j を BSGS で求め、誤差の位数の上限を q で割る。
            while (h != 1) {
                n /= q;
                long b = power(h, n);
                long j = 0;
                while (!baby.contains(b)) {
                    b = b * step % p;
                    j += int(baby.size());
                }
                j = (j + q - baby.at(b)) % q;
                long a = power(g, j);
                x = x * a % p;
                h = h * power(a, u) % p;
                g = power(g, q);
            }
        }
        y = x;
        m *= u;
    }
    // 残りは gcd(k,m) = 1 なので指数の逆元を使える。
    return int(power(y, mod_inv(k, m)));
}
