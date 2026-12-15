#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include "../modint_fast.hpp"
#include "convolution.hpp"
#include "subset_convolution.hpp"

// 各変数の次数を shape[i] 未満で打ち切る多変数畳み込み。法 998244353、係数は任意の int。
// 各軸の長さは正、入力はともに長さ n = ∏ shape[i] <= 2^22。第 0 軸が最下位、0 変数は定数 1 項。
// 長さ 2 以上の軸数を k として、時間 O(|shape| + (k+1)n log(n+1))、追加空間 O((k+1)n)。
inline std::vector<int> multivariate_convolution(const std::vector<int>& a, const std::vector<int>& b, const std::vector<int>& shape) {
    constexpr int mod = 998244353;
    int n = 1, k = 0;
    for (int d : shape) {
        assert(d >= 1 && d <= (1 << 22) / n);
        n *= d;
        if (d > 1) ++k;
    }
    assert(a.size() == b.size() && a.size() == unsigned(n));
    if (k <= 1) {
        auto c = convolution(a, b);
        c.resize(n);
        return c;
    }

    if (n <= 2 * (1 << k)) {
        // 長さ 3 以上の軸は高々 1 本（2 本なら n >= 9/4 × 2^k）。その軸の次数ごとに分け、
        // 残りの長さ 2 の軸は、桁の重ならない組を数える部分集合畳み込みで処理する。
        int d = 1, stride = 1;
        for (int len : shape) {
            if (len > 2) {
                d = len;
                break;
            }
            stride *= len;
        }
        int m = n / d;
        auto index = [&](int i, int j) { return (i / stride * d + j) * stride + i % stride; };
        std::vector<std::vector<fps_mint>> x(d, std::vector<fps_mint>(m)), y = x;
        for (int j = 0; j < d; ++j) {
            for (int i = 0; i < m; ++i) {
                x[j][i] = a[index(i, j)];
                y[j][i] = b[index(i, j)];
            }
        }
        std::vector<int> c(n);
        for (int j = 0; j < d; ++j) {
            std::vector<fps_mint> z(m);
            for (int l = 0; l <= j; ++l) {
                auto v = subset_convolution(x[l], y[j - l]);
                for (int i = 0; i < m; ++i) z[i] += v[i];
            }
            for (int i = 0; i < m; ++i) c[index(i, j)] = int(z[i].val());
        }
        return c;
    }

    // 下位の軸の長さの積 p ごとに、⌊(i+j)/p⌋ - ⌊i/p⌋ - ⌊j/p⌋ はその桁の繰り上がり。
    // i+j < n で繰り上がりは高々 k-1 回なので、色の和が一致するのは 0 回のときに限る。
    std::vector<int> color(n);
    int p = 1;
    for (int d : shape) {
        if (d == 1) continue;
        p *= d;
        for (int i = p; i < n; ++i) color[i] += i / p;
    }
    for (int& x : color) x %= k;
    int size = int(std::bit_ceil(unsigned(2 * n - 1)));
    auto transform = [&](const std::vector<int>& v) {
        std::vector<std::vector<int>> f(k, std::vector<int>(size));
        for (int i = 0; i < n; ++i) {
            int x = v[i] % mod;
            f[color[i]][i] = x < 0 ? x + mod : x;
        }
        for (auto& row : f) ntt(row);
        return f;
    };
    auto x = transform(a), y = transform(b);

    // 周波数ごとに色を巡回畳み込みする。積の和をまとめてから剰余を取る。
    std::vector<int> rhs(k);
    std::vector<__int128_t> sum(2 * k);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < k; ++j) rhs[j] = y[j][i];
        std::fill(sum.begin(), sum.end(), 0);
        for (int j = 0; j < k; ++j)
            for (int l = 0; l < k; ++l) sum[j + l] += long(x[j][i]) * rhs[l];
        for (int j = 0; j < k; ++j) x[j][i] = int((sum[j] + sum[j + k]) % mod);
    }
    for (auto& row : x) ntt(row, true);
    std::vector<int> c(n);
    for (int i = 0; i < n; ++i) c[i] = x[color[i]][i];
    return c;
}
