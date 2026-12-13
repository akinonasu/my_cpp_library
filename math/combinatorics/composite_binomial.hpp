#pragma once
#include <cassert>
#include <iostream>
#include <vector>
#include "../integer/ext_gcd.hpp"

// 正の int の法 m で nCk を計算する。n は long、k < 0 または k > n なら 0。
// m の素因数 p ごとの最大素数冪 q = p^e に対し、表のサイズは合計 S = Σq。
// 構築 O(√m+S)、空間 O(S+1)（表は約 8S バイト）。S が数百万程度までを想定。
// C は時間 O(1+Σ(1+log_p(n+1)))、追加空間 O(1)。m = 1 なら常に 0。
struct CompositeBinomial {
    explicit CompositeBinomial(int m) : mod_(m) {
        assert(m > 0);
        for (int p = 2; long(p) * p <= m; ++p) {
            if (m % p) continue;
            int q = 1, e = 0;
            do {
                q *= p;
                ++e;
                m /= p;
            } while (m % p == 0);
            add(p, q, e);
        }
        if (m > 1) add(m, m, 1);
    }

    int mod() const { return mod_; }

    int C(long n, long k) const {
        if (k < 0 || k > n) return 0;
        long ans = 0;
        for (const auto& t : tables_) ans = (ans + t.weight * t.choose(n, k)) % mod_;
        return int(ans);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << mod_ << ':';
        for (const auto& t : tables_) std::cerr << ' ' << t.p << '^' << t.e;
        std::cerr << '\n';
#endif
    }

   private:
    struct Table {
        int p, q, e;
        long weight;
        std::vector<int> fact, inv;

        long choose(long n, long k) const {
            long r = n - k, x = 1;
            int v = 0;
            while (n > 0) {
                // p の倍数を除く積は q 個で一周。分母との周期数の差は 0 または 1。
                if (n / q > k / q + r / q) x = x * fact.back() % q;
                x = x * fact[n % q] % q * inv[k % q] % q * inv[r % q] % q;
                n /= p;
                k /= p;
                r /= p;
                v += int(n - k - r);
                if (v >= e) return 0;
            }
            while (v > 0) {
                x = x * p % q;
                --v;
            }
            return x;
        }
    };
    int mod_;
    std::vector<Table> tables_;

    void add(int p, int q, int e) {
        // q で 1、他の素数冪で 0 となる CRT の係数。
        long d = mod_ / q;
        auto& t = tables_.emplace_back(p, q, e, d * mod_inv(d, q), std::vector<int>(q), std::vector<int>(q));
        t.fact[0] = 1;
        for (int i = 1; i < q; ++i) t.fact[i] = int(long(t.fact[i - 1]) * (i % p ? i : 1) % q);
        t.inv.back() = int(mod_inv(t.fact.back(), q));
        for (int i = q - 1; i > 0; --i) t.inv[i - 1] = int(long(t.inv[i]) * (i % p ? i : 1) % q);
    }
};
