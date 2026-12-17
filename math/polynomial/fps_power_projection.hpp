#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <vector>
#include "../convolution/convolution_large.hpp"
#include "../modint_fast.hpp"

// 法 998244353 で [x^n] g(x) f(x)^i を i = 0, ..., n の順に返す。f^0 = 1。
// 0 <= n < 2^21。係数は昇べき順の任意の int、不足分は 0。f の定数項も任意。
// 時間 O((n+1) log²(n+2))、追加空間 O(n+1)。
inline std::vector<int> fps_power_projection(const std::vector<int>& f, const std::vector<int>& g, int n) {
    namespace ntt = internal::large_convolution;
    assert(0 <= n && n < (1 << 21));
    int size = int(std::bit_ceil(unsigned(n + 1))), half = 2 * size;
    fps_mint c = f.empty() ? 0 : f[0];

    // P = x^(size-n) g, Q = 1-y(f-c)。取り出す次数を size にずらし、x の偶数次だけを繰り返し選ぶ。
    std::vector<fps_mint> p(2 * half), q(2 * half);
    for (int i = 0; i < int(std::min(g.size(), std::size_t(n + 1))); ++i) p[size - n + i] = g[i];
    q[0] = 1;
    for (int i = 1; i < int(std::min(f.size(), std::size_t(n + 1))); ++i) q[half + i] = -fps_mint(f[i]);

    // [x^w] P/Q を求める段階。P の x 次数は w 以下、Q は w 未満。
    // x^i y^j は添字 i+2wj に置くと、積で次の行に繰り上がらない。
    auto roots = ntt::roots(2 * half);
    fps_mint scale = fps_mint(half).inv(), avg = scale / 2;
    for (int w = size; w > 1; w /= 2) {
        ntt::transform<false>(p, roots);
        ntt::transform<false>(q, roots);
        // 分母・分子に Q(-x,y) を掛ける。隣り合う ±x での平均で偶数次を選び、x² を新たな x にする。
        // 分母は偶数次のみ。両方とも逆変換の長さ half で先に割る。
        for (int i = 0; i < half; ++i) {
            p[i] = (p[2 * i] * q[2 * i + 1] + p[2 * i + 1] * q[2 * i]) * avg;
            q[i] = q[2 * i] * q[2 * i + 1] * scale;
        }
        p.resize(half);
        q.resize(half);
        ntt::transform<true>(p, roots);
        ntt::transform<true>(q, roots);
        p.resize(2 * half);
        q.resize(2 * half);
        // 積の y 次数は分子が 2*size/w 未満、分母は 2*size/w 以下。巡回積で分母の最終行が先頭に重なる。
        // Q(x,0) = Q(0,y) = 1 なので、先頭行の x の正次数を最終行に戻せばよい。
        std::copy_n(q.begin() + 1, w / 2 - 1, q.begin() + half + 1);
        std::fill(q.begin() + 1, q.begin() + w / 2, 0);
        for (int j = 0; j < half; j += w) {
            std::fill_n(p.begin() + j + w / 2 + 1, w / 2 - 1, 0);
            std::fill_n(q.begin() + j + w / 2, w / 2, 0);
        }
    }

    // ここで Q = 1。x^1 の係数を読むと、定数項を除いた f-c に対する答えになる。
    std::vector<int> ans(n + 1);
    for (int i = 0; i <= n; ++i) ans[i] = int(p[2 * i + 1].val());
    if (c == 0) return ans;

    // f = (f-c)+c を二項展開し、ans[i]/i! と c^i/i! の畳み込みで定数項を戻す。
    std::vector<fps_mint> fact(n + 1, 1);
    std::vector<int> shift(n + 1);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
    fps_mint inv = fact[n].inv();
    for (int i = n; i >= 0; --i) {
        ans[i] = int((inv * ans[i]).val());
        shift[i] = int(inv.val());
        inv *= i;
    }
    fps_mint power = 1;
    for (int& x : shift) {
        x = int((power * x).val());
        power *= c;
    }
    ans = convolution_large(ans, shift);
    ans.resize(n + 1);
    for (int i = 0; i <= n; ++i) ans[i] = int((fact[i] * ans[i]).val());
    return ans;
}
