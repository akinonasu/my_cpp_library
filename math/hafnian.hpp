#pragma once
#include <cassert>
#include <type_traits>
#include <vector>
#include "matrix.hpp"
#include "modint.hpp"

// n 次対称行列のハフニアン。各完全マッチングの辺の重みの積を足す。対角成分は無視する。
// 0 次なら 1、奇数次なら 0。T は途中の計算も収まる可換環。除算は使わない。
// 時間 O(n^2 2^(n/2))、追加空間 O(n^4)。n = 38 程度までが目安。
template <class T>
T hafnian(const Matrix<T>& a) {
    int n = a.height();
    assert(n == a.width());
    if (n == 0) return T(1);
    if (n % 2) return T(0);
    int m = n / 2;

    // 末尾の 2 頂点を消すたびに新しい変数を掛け、最後に各変数を 1 回ずつ使う項を取る。
    // 各変数を x と 0 にした差で未使用の項を消すと、次数 m-1 では重複使用も残らない。
    using Poly = std::vector<T>;
    std::vector<std::vector<Poly>> work(m);
    // 各段で重み行列と、消した頂点どうしを結んだ分の係数 f（末尾）を持つ。
    for (int k = 1; k <= m; ++k) work[k - 1].assign(4 * k * k + 1, Poly(m, T(0)));
    auto& initial = work.back();
    initial.back()[0] = T(1);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) initial[i * n + j][0] = a[i][j];

    // c += x * a * b (mod x^m)
    auto add_product = [&](Poly& c, const Poly& a, const Poly& b) {
        // 18 (998244353 - 1)^2 + (998244353 - 1) < 2^64。係数ごとにまとめて剰余を取る。
        if constexpr (std::is_same_v<T, mint>) {
            if (m <= 19) {
                for (int d = 1; d < m; ++d) {
                    unsigned long sum = c[d].val();
                    for (int i = 0; i < d; ++i) sum += static_cast<unsigned long>(a[i].val()) * b[d - 1 - i].val();
                    c[d] = sum;
                }
                return;
            }
        }
        for (int i = 0; i < m - 1; ++i)
            for (int j = 0; j < m - 1 - i; ++j) c[i + j + 1] += a[i] * b[j];
    };

    auto solve = [&](auto& self, int size, int stride, const std::vector<Poly>& w) -> T {
        const Poly& f = w.back();
        if (size == 2) {
            T ans = 0;
            for (int i = 0; i < m; ++i) ans += f[i] * w[1][m - 1 - i];
            return ans;
        }
        int u = size - 2, v = size - 1;
        T skip = self(self, u, stride, w);
        auto& next = work[u / 2 - 1];
        // u と v を直接結ぶか、残る 1 辺 (i,j) を (i,u),(j,v) または (i,v),(j,u) に置き換える。
        next.back() = f;
        add_product(next.back(), f, w[u * stride + v]);
        for (int i = 0; i < u; ++i)
            for (int j = i + 1; j < u; ++j) {
                auto& edge = next[i * u + j];
                edge = w[i * stride + j];
                add_product(edge, w[i * stride + u], w[j * stride + v]);
                add_product(edge, w[i * stride + v], w[j * stride + u]);
            }
        return self(self, u, u, next) - skip;
    };
    return solve(solve, n, n, initial);
}
