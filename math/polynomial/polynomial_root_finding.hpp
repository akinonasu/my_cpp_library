#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"
#include "polynomial_division.hpp"

namespace internal::poly_roots {

using Poly = std::vector<int>;

inline void trim(Poly& a) {
    while (!a.empty() && !a.back()) a.pop_back();
}

// 互除法など、商が短いときの筆算。inv は b の最高次係数の逆元。
inline Poly remainder(Poly a, const Poly& b, int inv) {
    if (a.size() < b.size()) return a;
    int n = int(b.size()) - 1;
    for (int i = int(a.size()) - 1; i >= n; --i) {
        int q = fps::mul(a[i], inv);
        if (!q) continue;
        for (int j = 0; j < n; ++j) {
            int& x = a[i - n + j];
            x = fps::normalize(x - fps::mul(q, b[j]));
        }
    }
    a.resize(n);
    trim(a);
    return a;
}

inline Poly gcd(Poly a, Poly b) {
    trim(b);
    while (!b.empty()) {
        a = remainder(std::move(a), b, fps::power(b.back(), fps::mod - 2));
        a.swap(b);
    }
    return a;
}

// (x+c)^e mod f。上位ビットから処理し、奇数乗の補正は一次式を掛けるだけ。
inline Poly power_linear(int c, int e, const Poly& f) {
    int n = int(f.size()) - 1;
    int inv = fps::power(f.back(), fps::mod - 2);
    Poly rev_inv, a{c, 1};
    for (int i = int(std::bit_width(unsigned(e))) - 2; i >= 0; --i) {
        auto b = convolution(a, a);
        if (e >> i & 1) {
            b.push_back(0);
            for (int j = int(b.size()) - 1; j > 0; --j)
                b[j] = fps::normalize(b[j - 1] + fps::mul(c, b[j]));
            b[0] = fps::mul(c, b[0]);
        }
        int k = int(b.size()) - n;
        if (k < 128) {
            a = remainder(std::move(b), f, inv);
        } else {
            // 商は最大 n 項。反転した f の逆数を一度だけ作り、各二乗の剰余に使い回す。
            if (rev_inv.empty()) rev_inv = fps_inv({f.rbegin(), f.rend()}, n);
            auto q = convolution(Poly(b.rbegin(), b.rbegin() + k), rev_inv);
            q.resize(k);
            std::reverse(q.begin(), q.end());
            auto product = convolution(q, f);
            a.resize(n);
            for (int j = 0; j < n; ++j) a[j] = fps::normalize(b[j] - product[j]);
            trim(a);
        }
        if (a.empty()) break;
    }
    return a;
}

} // namespace internal::poly_roots

// 法 p = 998244353 で f(x) = 0 の解を重複なく昇順で返す。定数なら空列。
// 係数は昇べき順の任意の int で末尾の 0 も可。零多項式は不可。n = |f| <= 2^21。
// 乱択は分割にのみ使用し、答えは確定的。期待時間 O(n² log p)、追加空間 O(n)。
inline std::vector<int> polynomial_roots(const std::vector<int>& f) {
    namespace fps = internal::fps;
    namespace roots = internal::poly_roots;
    assert(f.size() <= (1 << 21));
    auto a = fps::prefix(f, 0, int(f.size()));
    roots::trim(a);
    assert(!a.empty());
    // x^p-x は体の全要素をちょうど一度ずつ根に持つ。
    if (a.size() > 2) {
        auto b = roots::power_linear(0, fps::mod, a);
        if (b.size() < 2) b.resize(2);
        b[1] = fps::normalize(b[1] - 1);
        a = roots::gcd(std::move(a), std::move(b));
    }

    std::vector<int> ans;
    std::vector<std::vector<int>> todo;
    todo.push_back(std::move(a));
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> shift(0, fps::mod - 1);
    while (!todo.empty()) {
        auto g = std::move(todo.back());
        todo.pop_back();
        if (g.size() == 1) continue;
        if (g.size() == 2) {
            ans.push_back(fps::mul(fps::normalize(-g[0]), fps::power(g[1], fps::mod - 2)));
            continue;
        }
        // 根 r を r+c が非零平方数かどうかで分ける。分割できなければ引き直す。
        while (true) {
            auto h = roots::power_linear(shift(rng), (fps::mod - 1) / 2, g);
            if (h.empty()) h.resize(1);
            h[0] = fps::normalize(h[0] - 1);
            auto d = roots::gcd(g, std::move(h));
            if (d.size() == 1 || d.size() == g.size()) continue;
            todo.push_back(polynomial_divmod(g, d).first);
            todo.push_back(std::move(d));
            break;
        }
    }
    std::sort(ans.begin(), ans.end());
    return ans;
}
