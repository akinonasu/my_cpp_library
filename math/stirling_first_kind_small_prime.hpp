#pragma once
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include "composite_binomial.hpp"

// 小さい素数 p での符号付き第 1 種スターリング数 s(n,k)。下降階乗 x(x-1)…(x-n+1) の x^k の係数。
// p <= 65535。構築時間・空間 O(p²)（係数表は p(p+1) バイト、p は数千程度を想定）。
// n >= 0。get は時間 O(1 + log_p(n+1))、追加空間 O(1)。k < 0 または k > n なら 0。
struct StirlingFirstKindSmallPrime {
    explicit StirlingFirstKindSmallPrime(int p) : comb_(p) {
        assert(2 <= p && p <= 65535);
        rows_.resize(p);
        rows_[0] = {1};
        for (int i = 1; i < p; ++i) {
            const auto& prev = rows_[i - 1];
            auto& row = rows_[i];
            row.resize(i + 1);
            row[i] = 1;
            for (int j = 1; j < i; ++j) row[j] = (prev[j - 1] + long(p - i + 1) * prev[j]) % p;
        }
    }

    int get(long n, long k) const {
        assert(n >= 0);
        int p = comb_.mod();
        long a = n / p;
        int b = int(n % p);
        if (k < a || k > n) return 0;

        // n = ap + b。下降階乗は (x^p - x)^a と長さ b の下降階乗の積。
        // k = a + (p-1)t + j。b > 0 なら定数項は 0 なので 1 <= j <= b に絞れる。
        int j = int((k - a) % (p - 1));
        if (j == 0 && b > 0) j = p - 1;
        if (j > b || j > k - a) return 0;
        long t = (k - a - j) / (p - 1);
        int ans = int(long(rows_[b][j]) * comb_.C(a, t) % p);
        return (a - t) % 2 && ans ? p - ans : ans;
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
