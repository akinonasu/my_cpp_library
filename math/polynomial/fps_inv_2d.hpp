#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"

// 法 998244353 で二変数の形式的冪級数の逆元を x^n, y^m で打ち切る。
// 入出力は x^i y^j の係数を i*m+j に置いた長さ n*m の列。入力は任意の int。
// n,m >= 0、n*m <= 2^22。空なら空を返し、それ以外は定数項が法で非零であること。
// 時間 O(nm log(nm+2) + 1)、追加空間 O(nm+1)。
inline std::vector<int> fps_inv_2d(const std::vector<int>& a, int n, int m) {
    assert(n >= 0 && m >= 0 && long(n) * m <= (1 << 22) && n * m == int(a.size()));
    if (a.empty()) return {};
    if (n == 1) return fps_inv(a, m);
    if (m == 1) return fps_inv(a, n);
    namespace fps = internal::fps;
    auto g = fps_inv(a, m);
    // y の次数は積でも 2m-2 以下。行をまたいで繰り上がらない幅で一次元に詰める。
    int w = 2 * m - 1;
    auto extend = [&](auto&& self, int k) -> void {
        if (k == 1) return;
        int l = (k + 1) / 2;
        self(self, l);
        int size = int(std::bit_ceil(unsigned(k * w)));
        std::vector<int> f(size), h(size);
        for (int i = 0; i < k; ++i)
            for (int j = 0; j < m; ++j) f[i * w + j] = fps::normalize(a[i * m + j]);
        for (int i = 0; i < l; ++i) std::copy_n(g.begin() + i * m, m, h.begin() + i * w);
        ntt(h);
        auto multiply = [&] {
            ntt(f);
            for (int i = 0; i < size; ++i) f[i] = fps::mul(f[i], h[i]);
            ntt(f, true);
        };

        // g は x^l までの逆元。a*g-1 のうち必要な [l,k) 行に巡回積の折り返しは届かない。
        multiply();
        std::fill_n(f.begin(), l * w, 0);
        for (int i = l; i < k; ++i) std::fill_n(f.begin() + i * w + m, m - 1, 0);
        std::fill(f.begin() + k * w, f.end(), 0);
        // g ← g - (a*g-1)*g。誤差の二乗は x^k で消える。
        multiply();
        g.resize(k * m);
        for (int i = l; i < k; ++i)
            for (int j = 0; j < m; ++j) g[i * m + j] = fps::normalize(-f[i * w + j]);
    };
    extend(extend, n);
    return g;
}
