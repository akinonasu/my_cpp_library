#pragma once
#include <cassert>
#include <iostream>
#include <vector>
#include "convolution.hpp"

// オンライン畳み込み。空の 2 列に任意の int を 1 項ずつ追加する。
// push(a_i, b_i) は Σ_{j=0}^i a_j b_{i-j} を法 998244353 で返す（0 始まり）。
// 構築 O(1)、push は n 回で合計 O(n log²(n+1))、空間 O(n)。size は O(1)。
// n <= 2^24 - 2 とする（下のブロック幅 w が最大 2^22 で、変換長は 2^23 以下）。
struct RelaxedConvolution {
    int size() const { return int(a_.size()); }

    int push(int a, int b) {
        int i = size();
        assert(i < (1 << 24) - 2);
        a_.push_back(a);
        b_.push_back(b);

        // 添字の小さい方を含む [w-1, 2w-1) と、大きい方を含む [kw-1, (k+1)w-1) を組にする。
        // w は 2 冪、k >= 1。後者が揃う i = (k+1)w-2 が積の最低次数でもある。
        for (int w = 1; 2 * w <= i + 2 && (i + 2) % w == 0; w *= 2) {
            int l = w - 1, r = i + 1 - w;
            if (int(c_.size()) < i + 2 * w - 1) c_.resize(i + 2 * w - 1);
            add(l, r, w);
            if (l != r) add(r, l, w);
        }
        return c_[i];
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << c_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<int> a_, b_, c_;

    void add(int l, int r, int w) {
        std::vector<int> x(a_.begin() + l, a_.begin() + l + w);
        std::vector<int> y(b_.begin() + r, b_.begin() + r + w);
        auto product = convolution(x, y);
        for (int j = 0; j < int(product.size()); ++j) {
            int& v = c_[l + r + j];
            v += product[j];
            if (v >= 998244353) v -= 998244353;
        }
    }
};
