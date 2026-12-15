#pragma once
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>
#include "prime.hpp"

// 素数 p とその原始根 g を固定して g^x ≡ a (mod p) を繰り返し解く。
// s = ⌊√p⌋、k = s 以下の素数の個数。構築はハッシュが一様なら期待時間・作業空間 O(√(p(k+1)))。
// 構築後の空間 O(s)。get(a) は時間 O(log p)、追加空間 O(1)。
struct FixedDiscreteLog {
    FixedDiscreteLog(int g, int p) : p_(p) {
        assert(1 <= g && g < p);
        int s = int(std::sqrt(static_cast<long double>(p)));
        log_.resize(s + 1);
        log_[0] = -1;
        PrimeSieve sieve(s);

        // BSGS の表を全素数で共有する。w + k*p/w が小さくなる幅を選ぶ。
        int w = 1;
        while (4L * w * w <= long(p) * int(sieve.primes().size())) w *= 2;
        // g^j の下位ビットで振り分け、同じバケットの指数を連結する。
        std::vector<int> head(w, -1);
        std::vector<std::pair<int, int>> baby(w);
        long step = 1;
        for (int j = 0; j < w; ++j) {
            int h = int(step) & (w - 1);
            baby[j] = {int(step), head[h]};
            head[h] = j;
            step = step * g % p;
        }
        for (int i = 2; i <= s; ++i) {
            int q = sieve.min_factor(i);
            if (q != i) {
                log_[i] = int((long(log_[q]) + log_[i / q]) % (p - 1));
                continue;
            }
            // i*g^shift = g^j なら log_g(i) ≡ j-shift (mod p-1)。
            long x = i;
            for (long shift = 0; shift < p - 1; shift += w) {
                int j = head[int(x) & (w - 1)];
                while (j != -1 && baby[j].first != x) j = baby[j].second;
                if (j != -1) {
                    log_[i] = int((j - shift + p - 1) % (p - 1));
                    break;
                }
                x = x * step % p;
            }
        }
    }

    // 最小の非負指数。a ≡ 0 なら -1。
    int get(long a) const {
        a %= p_;
        if (a < 0) a += p_;
        if (a == 0) return -1;

        // 互除法で r ≡ a*d を保つ。u*|d| + r*|v| = p なので
        // r が初めて √p 以下になった時点では u > √p、従って |d| も √p 以下。
        int u = p_, r = int(a), v = 0, d = 1;
        while (r >= int(log_.size())) {
            int q = u / r;
            u -= q * r;
            v -= q * d;
            std::swap(u, r);
            std::swap(v, d);
        }
        long x = log_[r] - log_[std::abs(d)];
        if (d < 0) x += (p_ - 1) / 2; // log_g(-1)
        return int((x + p_ - 1) % (p_ - 1));
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(log_.size()); ++i) {
            if (i > 0) std::cerr << ' ';
            std::cerr << log_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int p_;
    std::vector<int> log_;
};
