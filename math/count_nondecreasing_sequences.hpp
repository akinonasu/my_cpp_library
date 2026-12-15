#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include "combination.hpp"
#include "convolution/convolution.hpp"

// 各位置で lower[i] <= x[i] < upper[i] を満たす広義単調増加整数列の個数を法 998244353 で返す。
// 2 配列は同じ長さ n。空なら 1、条件を満たせなければ 0。上下限自体は単調でなくてもよい。
// n > 0 なら s = max(n, upper.back()-lower.front()) <= 2^22。時間 O(s log²(s+1))、追加空間 O(s)。
inline mint count_nondecreasing_sequences(const std::vector<int>& lower, const std::vector<int>& upper) {
    assert(lower.size() == upper.size() && lower.size() <= (1 << 22));
    int n = int(lower.size());
    if (!n) return 1;
    std::vector<int> lo = lower, hi = upper;
    for (int i = 1; i < n; ++i) lo[i] = std::max(lo[i], lo[i - 1]);
    for (int i = n - 2; i >= 0; --i) hi[i] = std::min(hi[i], hi[i + 1]);
    for (int i = 0; i < n; ++i)
        if (lo[i] >= hi[i]) return 0;

    // 列 i へ右に入る高さが x[i]。次の列に入るまで hi[i+1]-1 まで上がれる。
    // 左・下へは戻れないので、右や上にはみ出した部分の値を計算しても答えには影響しない。
    assert(long(hi.back()) - lo.front() <= (1 << 22));
    int m = hi.back() - lo.front(), size = int(std::bit_ceil(unsigned(std::max(m, n))));
    std::vector<mint> left(size), bottom(size);
    std::fill_n(left.begin(), hi[0] - lo[0], mint(1));
    for (int& x : lo) x -= lower[0];
    for (int i = 0; i < n; ++i) hi[i] = hi[std::min(i + 1, n - 1)] - lower[0];

    Combination<mint> comb(2 * size);
    // 全域を通れる一辺 d の正方形。同じ大きさで共通な 2 種類の係数の NTT を保存する。
    std::vector<std::vector<int>> straight(std::bit_width(unsigned(size))), turn(straight.size());
    auto square = [&](int x, int y, int d) {
        int level = std::countr_zero(unsigned(d));
        auto& a = straight[level];
        auto& b = turn[level];
        if (a.empty()) {
            a.resize(2 * d);
            b.resize(2 * d);
            for (int i = 0; i < d; ++i) a[i] = comb.C(d - 1 + i, i).val();
            for (int i = 0; i < 2 * d - 1; ++i) b[i] = comb.fact(i).val();
            ntt(a);
            ntt(b);
        }

        std::vector<mint> top(d), right(d);
        auto send = [&](const mint* src, std::vector<mint>& opposite, std::vector<mint>& adjacent) {
            if (std::all_of(src, src + d, [](mint v) { return v == 0; })) return;
            // 対辺へ i から j への経路数は C(d-1+j-i, j-i)。隣辺へは C(d-1-i+j, j) で、
            // 分母の (d-1-i)! と j! を外に出すと、積の d-1+j 次を取ればよい（巡回しても重ならない）。
            std::vector<int> u(2 * d), v(2 * d);
            for (int i = 0; i < d; ++i) {
                u[i] = src[i].val();
                v[i] = (src[i] * comb.inv_fact(d - 1 - i)).val();
            }
            ntt(u);
            ntt(v);
            for (int i = 0; i < 2 * d; ++i) {
                u[i] = int(long(u[i]) * a[i] % mint::mod());
                v[i] = int(long(v[i]) * b[i] % mint::mod());
            }
            ntt(u, true);
            ntt(v, true);
            for (int j = 0; j < d; ++j) {
                opposite[j] += u[j];
                adjacent[j] += comb.inv_fact(j) * v[d - 1 + j];
            }
        };
        send(left.data() + y, right, top);
        send(bottom.data() + x, top, right);
        std::copy(right.begin(), right.end(), left.begin() + y);
        std::copy(top.begin(), top.end(), bottom.begin() + x);
    };

    // 左辺・下辺の直前の値を右辺・上辺の値で上書きする。各段で分割するのは単調な境界に触れる正方形だけ。
    auto solve = [&](this auto&& self, int x, int y, int d) -> void {
        if (x >= n || y >= m) return;
        int r = std::min(n, x + d), t = std::min(m, y + d);
        if (hi[r - 1] <= y || lo[x] >= t) {
            std::fill_n(left.begin() + y, d, mint(0));
            std::fill_n(bottom.begin() + x, d, mint(0));
        } else if (d <= 512) {
            for (int i = x; i < r; ++i) {
                int l = std::clamp(lo[i], y, t), u = std::clamp(hi[i], y, t);
                mint value = l == y ? bottom[i] : 0;
                std::fill(left.begin() + y, left.begin() + l, mint(0));
                for (int j = l; j < u; ++j) left[j] = value += left[j];
                std::fill(left.begin() + u, left.begin() + t, mint(0));
                bottom[i] = left[t - 1];
            }
        } else if (lo[r - 1] <= y && hi[x] >= t) {
            if (r == n && t == m) {
                // 終点を含むなら、そこへの寄与だけを直接足す。
                mint ans = 0;
                for (int i = x; i < n; ++i) ans += bottom[i] * comb.C(n - 1 - i + m - 1 - y, n - 1 - i);
                for (int j = y; j < m; ++j) ans += left[j] * comb.C(m - 1 - j + n - 1 - x, m - 1 - j);
                left[m - 1] = ans;
            } else {
                square(x, y, d);
            }
        } else {
            int h = d / 2;
            self(x, y, h);
            self(x + h, y, h);
            self(x, y + h, h);
            self(x + h, y + h, h);
        }
    };
    solve(0, 0, size);
    return left[m - 1];
}
