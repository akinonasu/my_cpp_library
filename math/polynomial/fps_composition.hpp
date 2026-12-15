#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"

namespace internal::fps {

// N = |f|, m = N/w。F(y)/Q(x,y) の y 次数 [N-m,N) を x^w で打ち切って返す。
// x^i y^j は添字 i+2wj に詰め、積で x の次数が次の行に繰り上がらないようにする。
inline std::vector<int> compose_window(const std::vector<int>& f, std::vector<int> q, int w) {
    int n = int(f.size());
    if (w == 1) {
        // Q(0,y) = 1 なので分子 F(y) そのもの。
        std::vector<int> a(2 * n);
        for (int i = 0; i < n; ++i) a[2 * i] = f[n - 1 - i];
        return a;
    }

    // R(x²,y) = Q(x,y)Q(-x,y)。NTT の前後半が x と -x に対応する。
    ntt(q);
    std::vector<int> r(2 * n);
    for (int i = 0; i < 2 * n; ++i) r[i] = mul(q[i], q[i + 2 * n]);
    ntt(r, true);

    // y^0 の係数は 1。巡回積でそこに折り返した y^(2m) の正次数を戻す。
    r.resize(4 * n);
    std::copy_n(r.begin() + 1, w / 2 - 1, r.begin() + 2 * n + 1);
    std::fill(r.begin() + 1, r.begin() + w, 0);
    for (int j = w; j < 2 * n; j += w) std::fill_n(r.begin() + j + w / 2, w / 2, 0);

    // F/Q = Q(-x,y) F/R(x²,y)。Q の y 次数は高々 m なので、再帰先で 2m 行あれば足りる。
    auto a = compose_window(f, std::move(r), w / 2);
    ntt(a);
    for (int i = 0; i < 2 * n; ++i) {
        std::swap(q[i], q[i + 2 * n]);
        q[i] = mul(q[i], a[i]);
        q[i + 2 * n] = mul(q[i + 2 * n], a[i]);
    }
    ntt(q, true);
    // 積の 2m 行目以降は先頭 m 行にしか折り返さない。
    for (int j = 0; j < 2 * n; j += 2 * w) {
        std::copy_n(q.begin() + 2 * n + j, w, a.begin() + j);
        std::fill_n(a.begin() + j + w, w, 0);
    }
    return a;
}

} // namespace internal::fps

// 法 998244353 で f(g(x)) の先頭 n 項を昇べき順で返す。係数は任意の int、不足分は 0。
// 0 <= n <= 2^21。n > 0 では g の定数項が 0。時間 O(n log²(n+2))、追加空間 O(n log(n+2))。
inline std::vector<int> fps_compose(const std::vector<int>& f, const std::vector<int>& g, int n) {
    namespace fps = internal::fps;
    assert(0 <= n && n <= (1 << 21));
    if (!n) return {};
    assert(g.empty() || fps::normalize(g[0]) == 0);

    // f を N 項で打ち切り、係数を逆順にした F(y) = y^(N-1) f(1/y) を考える。
    // F(y)/(1-yg(x)) の y^(N-1) の係数が f(g(x))。
    int size = int(std::bit_ceil(unsigned(n)));
    std::vector<int> q(4 * size);
    q[0] = 1;
    int m = int(std::min(g.size(), std::size_t(n)));
    for (int i = 1; i < m; ++i) q[2 * size + i] = fps::normalize(-(g[i] % fps::mod));
    auto res = fps::compose_window(fps::prefix(f, 0, size), std::move(q), size);
    res.resize(n);
    return res;
}
