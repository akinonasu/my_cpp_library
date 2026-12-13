#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "../modular/mod_sqrt.hpp"

// 法 998244353 の形式的冪級数。係数は昇べき順で入力し、足りない係数は 0。
// 入力は任意の int、出力は [0, 998244353) の n 項。共通の事前条件は 0 <= n <= 2^22。
// 各演算は時間 O(n log(n+2))、追加空間 O(n+1)。整数べきのみ指数の二分累乗に O(log(k+1)) もかかる。
namespace internal::fps {

inline constexpr int mod = 998244353;

inline int normalize(int x) {
    x %= mod;
    return x < 0 ? x + mod : x;
}

inline int mul(int x, int y) { return int(long(x) * y % mod); }

inline int power(int x, long k) {
    int y = 1;
    for (; k; k >>= 1) {
        if (k & 1) y = mul(y, x);
        x = mul(x, x);
    }
    return y;
}

inline std::vector<int> prefix(const std::vector<int>& a, int l, int n) {
    int m = int(std::min(a.size(), std::size_t(l + n)));
    std::vector<int> b(n);
    for (int i = l; i < m; ++i) b[i - l] = normalize(a[i]);
    return b;
}

} // namespace internal::fps

// 逆元 1/a。n > 0 なら定数項は非零。
inline std::vector<int> fps_inv(const std::vector<int>& a, int n) {
    assert(0 <= n && n <= (1 << 22));
    if (!n) return {};
    namespace fps = internal::fps;
    assert(!a.empty() && fps::normalize(a[0]) != 0);
    std::vector<int> g{fps::power(fps::normalize(a[0]), fps::mod - 2)};
    for (int m = 1; m < n; m *= 2) {
        int k = std::min(n, 2 * m);
        auto f = fps::prefix(a, 0, k);
        f.resize(2 * m);
        auto h = g;
        h.resize(2 * m);
        ntt(f);
        ntt(h);
        for (int i = 0; i < 2 * m; ++i) f[i] = fps::mul(f[i], h[i]);
        ntt(f, true);
        // a*g の上半分は巡回積でも正確。下半分を消した誤差に再び g を掛けて補正する。
        std::fill(f.begin(), f.begin() + m, 0);
        ntt(f);
        for (int i = 0; i < 2 * m; ++i) f[i] = fps::mul(f[i], h[i]);
        ntt(f, true);
        g.resize(k);
        for (int i = m; i < k; ++i) g[i] = f[i] ? fps::mod - f[i] : 0;
    }
    return g;
}

// 対数 log(a)。n > 0 なら定数項は 1。
inline std::vector<int> fps_log(const std::vector<int>& a, int n) {
    assert(0 <= n && n <= (1 << 22));
    if (!n) return {};
    namespace fps = internal::fps;
    assert(!a.empty() && fps::normalize(a[0]) == 1);
    if (n == 1) return {0};

    // log(a) = ∫ a'/a。積の次数は n-2 まであればよい。
    int m = int(std::min(a.size(), std::size_t(n))) - 1;
    std::vector<int> derivative(m);
    for (int i = 1; i <= m; ++i) derivative[i - 1] = fps::mul(fps::normalize(a[i]), i);
    auto product = convolution(derivative, fps_inv(a, n - 1));
    product.resize(n - 1);
    std::vector<int> inverse(n), res(n);
    inverse[1] = 1;
    for (int i = 2; i < n; ++i) inverse[i] = fps::mod - fps::mul(fps::mod / i, inverse[fps::mod % i]);
    for (int i = 1; i < n; ++i) res[i] = fps::mul(product[i - 1], inverse[i]);
    return res;
}

// 指数 exp(a)。定数項は 0（空列も可）。
inline std::vector<int> fps_exp(const std::vector<int>& a, int n) {
    assert(0 <= n && n <= (1 << 22));
    if (!n) return {};
    namespace fps = internal::fps;
    assert(a.empty() || fps::normalize(a[0]) == 0);
    std::vector<int> g{1};
    for (int m = 1; m < n; m *= 2) {
        int k = std::min(n, 2 * m);
        auto log = fps_log(g, k);
        auto delta = fps::prefix(a, m, k - m);
        // g <- g * (1 + a - log(g))。補正の非零部分は m 次以降だけ。
        for (int i = m; i < k; ++i) delta[i - m] = fps::normalize(delta[i - m] - log[i]);
        auto h = convolution(delta, g);
        g.insert(g.end(), h.begin(), h.begin() + (k - m));
    }
    return g;
}

// 非負整数 k に対する a^k。k = 0 では a が零でも 1。
inline std::vector<int> fps_pow(const std::vector<int>& a, long k, int n) {
    assert(0 <= n && n <= (1 << 22) && k >= 0);
    if (!n) return {};
    if (!k) {
        std::vector<int> res(n);
        res[0] = 1;
        return res;
    }
    namespace fps = internal::fps;
    int m = int(std::min(a.size(), std::size_t(n))), lead = 0;
    while (lead < m && fps::normalize(a[lead]) == 0) ++lead;
    if (lead == m || (lead && k > (n - 1) / lead)) return std::vector<int>(n);
    int shift = int(lead * k);
    int c = fps::normalize(a[lead]), scale = fps::power(c, fps::mod - 2);
    auto f = fps::prefix(a, lead, n - shift);
    for (int& x : f) x = fps::mul(x, scale);
    auto h = fps_log(f, n - shift);
    for (int& x : h) x = fps::mul(x, int(k % fps::mod));
    h = fps_exp(h, n - shift);
    scale = fps::power(c, k);
    std::vector<int> res(n);
    for (int i = 0; i < n - shift; ++i) res[shift + i] = fps::mul(h[i], scale);
    return res;
}

// 平方根を 1 つ求める。なければ {false, {}}。先頭の非零係数は小さい方を選び、不定な末尾は 0。
inline std::pair<bool, std::vector<int>> fps_sqrt(const std::vector<int>& a, int n) {
    assert(0 <= n && n <= (1 << 22));
    namespace fps = internal::fps;
    int m = int(std::min(a.size(), std::size_t(n))), lead = 0;
    while (lead < m && fps::normalize(a[lead]) == 0) ++lead;
    if (lead == m) return {true, std::vector<int>(n)};
    if (lead & 1) return {false, {}};
    long c = mod_sqrt(fps::normalize(a[lead]), fps::mod);
    if (c < 0) return {false, {}};
    std::vector<int> g{int(c)};
    int len = n - lead;
    for (int i = 1; i < len; i *= 2) {
        int k = std::min(len, 2 * i);
        // g <- (g + a/g) / 2。既に正しい下半分は残し、上半分のみ追加する。
        auto h = convolution(fps::prefix(a, lead, k), fps_inv(g, k));
        g.resize(k);
        for (int j = i; j < k; ++j) g[j] = fps::mul(h[j], (fps::mod + 1) / 2);
    }
    std::vector<int> res(n);
    std::copy(g.begin(), g.end(), res.begin() + lead / 2);
    return {true, std::move(res)};
}
