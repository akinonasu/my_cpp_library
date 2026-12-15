#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include "combination.hpp"
#include "multiplicative_order.hpp"

// 素数 p = Mint::mod() と q を固定して 0 <= n <= max_n < p の q 二項係数を求める。
// 動的な法は構築前に設定し、使用中は固定する。k < 0 または n < k なら 0。
// q != 0 のとき位数 d の計算に加え、L = min(max_n, d-1) + max_n/d として
// 構築時間 O(L + log p)、表の空間 O(L+1)。q = 0 は構築時間・空間 O(1)。C は O(1)。
template <class Mint = mint>
struct QBinomialCoefficient {
    QBinomialCoefficient(int max_n, Mint q) : max_n_(max_n) {
        assert(0 <= max_n && max_n < long(Mint::mod()));
        if (q == 0) return;
        order_ = int(multiplicative_order(q.val(), Mint::mod()));
        comb_.fact(max_n / order_);
        if (order_ == 1) return;

        // [i]_q = 1 + q [i-1]_q は 1 <= i < d で非零。逆階乗の表に一時保存する。
        int r = std::min(max_n, order_ - 1);
        fact_.resize(r + 1);
        inv_fact_.resize(r + 1);
        fact_[0] = 1;
        Mint x = 0;
        for (int i = 1; i <= r; ++i) {
            x = 1 + q * x;
            fact_[i] = fact_[i - 1] * x;
            inv_fact_[i - 1] = x;
        }
        inv_fact_[r] = fact_[r].inv();
        for (int i = r; i > 0; --i) inv_fact_[i - 1] *= inv_fact_[i];
    }

    Mint C(int n, int k) {
        assert(0 <= n && n <= max_n_);
        if (k < 0 || k > n) return 0;
        if (order_ == 0) return 1;
        if (order_ == 1) return comb_.C(n, k);

        // q-Lucas の定理: [ad+r, bd+s]_q = C(a,b) [r,s]_q。
        int r = n % order_, s = k % order_;
        if (s > r) return 0;
        Mint low = fact_[r] * inv_fact_[s] * inv_fact_[r - s];
        if (n < order_) return low;
        return comb_.C(n / order_, k / order_) * low;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "order " << order_ << '\n';
        comb_.dump();
        for (int i = 0; i < int(fact_.size()); ++i) {
            std::cerr << i << ": " << fact_[i].val() << ' ' << inv_fact_[i].val() << '\n';
        }
#endif
    }

   private:
    int max_n_, order_ = 0;
    Combination<Mint> comb_;
    std::vector<Mint> fact_, inv_fact_;
};
