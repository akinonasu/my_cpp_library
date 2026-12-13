#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

namespace internal {
template <int p>
constexpr long convolution_mod_power(long x, int e) {
    long res = 1;
    while (e > 0) {
        if (e & 1) res = res * x % p;
        x = x * x % p;
        e >>= 1;
    }
    return res;
}

// 順変換は長い区間から、逆変換は短い区間から処理し、ビット反転の並べ替えを省く。
template <int p, int root>
void convolution_mod_ntt(std::vector<int>& a, bool inverse) {
    int n = int(a.size());
    for (int half = 1; half < n; half *= 2) {
        int len = inverse ? 2 * half : n / half;
        int e = (p - 1) / len;
        long step = convolution_mod_power<p>(root, inverse ? p - 1 - e : e);
        for (int l = 0; l < n; l += len) {
            long w = 1;
            for (int i = l; i < l + len / 2; ++i) {
                int u = a[i], v = a[i + len / 2];
                if (inverse) v = int(v * w % p);
                int sum = u + v, diff = u - v;
                if (sum >= p) sum -= p;
                if (diff < 0) diff += p;
                a[i] = sum;
                a[i + len / 2] = inverse ? diff : int(diff * w % p);
                w = w * step % p;
            }
        }
    }
    if (inverse) {
        long scale = convolution_mod_power<p>(n, p - 2);
        for (int& x : a) x = int(x * scale % p);
    }
}
} // namespace internal

// 正の int の法 mod で多項式の積を求め、各係数を [0, mod) で返す。係数は int または long。
// 片方が空なら空配列。それ以外は結果の長さ n = |a|+|b|-1 が 2^24 以下であること。
// 時間 O(n log(n+1))、追加空間 O(n)。短い方が 32 項以下なら直接計算する。
template <class T = int>
std::vector<int> convolution_mod(const std::vector<T>& a, const std::vector<T>& b, int mod = 1'000'000'007) {
    assert(mod >= 1);
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1 << 24));
    int n = int(a.size() + b.size() - 1);
    if (mod == 1) return std::vector<int>(n);
    auto value = [mod](T x) {
        int r = int(x % mod);
        return r < 0 ? r + mod : r;
    };
    if (std::min(a.size(), b.size()) <= 32) {
        std::vector<int> res(n);
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j)
                res[i + j] = int((res[i + j] + long(value(a[i])) * value(b[j])) % mod);
        return res;
    }

    int size = int(std::bit_ceil(unsigned(n)));
    auto multiply = [&]<int p, int root>() {
        std::vector<int> x(size), y(size);
        for (int i = 0; i < int(a.size()); ++i) x[i] = value(a[i]) % p;
        for (int i = 0; i < int(b.size()); ++i) y[i] = value(b[i]) % p;
        internal::convolution_mod_ntt<p, root>(x, false);
        internal::convolution_mod_ntt<p, root>(y, false);
        for (int i = 0; i < size; ++i) x[i] = int(long(x[i]) * y[i] % p);
        internal::convolution_mod_ntt<p, root>(x, true);
        x.resize(n);
        return x;
    };
    // 正規化した整数係数の積は各項が 2^23 (mod-1)^2 以下で、3 素数の積より小さい。
    constexpr int p = 167772161, q = 469762049, r = 754974721;
    constexpr long pq = long(p) * q;
    auto x = multiply.template operator()<p, 3>();
    auto y = multiply.template operator()<q, 3>();
    auto z = multiply.template operator()<r, 11>();
    constexpr long inv_p = internal::convolution_mod_power<q>(p, q - 2);
    constexpr long inv_pq = internal::convolution_mod_power<r>(pq % r, r - 2);
    long scale = pq % mod;
    for (int i = 0; i < n; ++i) {
        // 係数 = u + pq * v。最後の積だけ先に pq を mod で割り、long に収める。
        long t = (y[i] - x[i] + q) * inv_p % q;
        long u = x[i] + p * t;
        long v = (z[i] - u % r + r) * inv_pq % r;
        x[i] = int((u + scale * v) % mod);
    }
    return x;
}
