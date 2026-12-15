#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include "composite_binomial.hpp"

// 小さい素数 p (2 <= p <= 65535) を法として第 2 種スターリング数 S(n,k) を求める。
// n は非負の long。S(0,0) = 1、k < 0 または k > n なら 0。
// 構築時間・空間 O(p²)（三角表は p(p+1) バイト、p は数千程度を想定）。get は時間 O(1 + log_p(n+1))、追加空間 O(1)。
struct StirlingSecondKindSmallPrime {
    explicit StirlingSecondKindSmallPrime(int p) : comb_(p) {
        assert(2 <= p && p <= 65535);
        rows_.resize(p);
        rows_[0] = {1};
        for (int i = 1; i < p; ++i) {
            const auto& prev = rows_[i - 1];
            auto& row = rows_[i];
            row.resize(i + 1);
            row[i] = 1;
            for (int j = 1; j < i; ++j) row[j] = (prev[j - 1] + long(j) * prev[j]) % p;
        }
    }

    int get(long n, long k) const {
        assert(n >= 0);
        if (k < 0 || k > n) return 0;
        if (k == 0) return n == 0;

        // S(n,k) は 1 / ∏_{j=1}^k (1-jx) の x^(n-k) 係数。p 個ずつの積は 1-x^(p-1)。
        // k = ap+b (1 <= b <= p) とし、b = p のときは 1-px = 1 なので p-1 と同じ。
        int p = comb_.mod();
        long a = (k - 1) / p;
        int b = std::min(int(k - a * p), p - 1);
        long q = (n - k) / (p - 1);
        int r = int((n - k) % (p - 1));

        // 分母を (1-x^(p-1))^(a+1) に揃えると、分子は ∏_{j=b+1}^{p-1} (1-jx)。
        // 次数は p-1 未満なので r 次係数 S(b+r,b) だけが寄与する。
        if (b + r >= p) return 0;
        return int(long(rows_[b + r][b]) * comb_.C(a + q, a) % p);
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : rows_) {
            std::cerr << '[';
            for (int j = 0; j < int(row.size()); ++j) {
                if (j) std::cerr << ' ';
                std::cerr << row[j];
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    CompositeBinomial comb_;
    std::vector<std::vector<std::uint16_t>> rows_;
};
