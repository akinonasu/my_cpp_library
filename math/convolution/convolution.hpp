#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

// 法 998244353 の数論変換。a の長さ n は 1 以上 2^23 以下の 2 冪、各要素は [0, 998244353)。
// inverse が真なら逆変換し、正規化まで行う。時間 O(n log(n+1))、追加空間 O(1)。
inline void ntt(std::vector<int>& a, bool inverse = false) {
    constexpr int mod = 998244353;
    int n = int(a.size());
    assert(1 <= n && n <= (1 << 23) && std::has_single_bit(unsigned(n)));
    auto power = [](long x, int e) {
        long res = 1;
        while (e > 0) {
            if (e & 1) res = res * x % mod;
            x = x * x % mod;
            e >>= 1;
        }
        return res;
    };

    // 添字のビット反転順に並べ替える。
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        int e = (mod - 1) / len;
        long root = power(3, inverse ? mod - 1 - e : e);
        for (int l = 0; l < n; l += len) {
            long w = 1;
            for (int i = l; i < l + len / 2; ++i) {
                int u = a[i], v = int(w * a[i + len / 2] % mod);
                a[i] = u + v < mod ? u + v : u + v - mod;
                a[i + len / 2] = u >= v ? u - v : u - v + mod;
                w = w * root % mod;
            }
        }
    }
    if (inverse) {
        long scale = power(n, mod - 2);
        for (int& x : a) x = int(x * scale % mod);
    }
}

// 多項式の積を法 998244353 で求める。係数は int, long または同じ法の ModInt。
// 片方が空なら空配列。それ以外は結果の長さ n = |a|+|b|-1 が 2^23 以下であること。
// 時間 O(n log(n+1))、追加空間 O(n)。短い方が 32 項以下なら直接計算する。
template <class T = int>
std::vector<T> convolution(const std::vector<T>& a, const std::vector<T>& b) {
    constexpr int mod = 998244353;
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1 << 23));
    if constexpr (requires { T::mod(); }) assert(T::mod() == mod);
    int n = int(a.size() + b.size() - 1);
    int size = int(std::bit_ceil(unsigned(n)));
    auto value = [](T v) {
        if constexpr (requires { v.val(); }) {
            return int(v.val());
        } else {
            int x = int(v % mod);
            return x < 0 ? x + mod : x;
        }
    };
    std::vector<int> x;
    if (std::min(a.size(), b.size()) <= 32) {
        x.resize(n);
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j)
                x[i + j] = int((x[i + j] + long(value(a[i])) * value(b[j])) % mod);
    } else {
        x.resize(size);
        std::vector<int> y(size);
        for (int i = 0; i < int(a.size()); ++i) x[i] = value(a[i]);
        for (int i = 0; i < int(b.size()); ++i) y[i] = value(b[i]);
        ntt(x);
        ntt(y);
        for (int i = 0; i < size; ++i) x[i] = int(long(x[i]) * y[i] % mod);
        ntt(x, true);
    }
    if constexpr (std::is_same_v<T, int>) {
        x.resize(n);
        return x;
    } else {
        return std::vector<T>(x.begin(), x.begin() + n);
    }
}
