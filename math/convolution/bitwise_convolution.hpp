#pragma once
#include <bit>
#include <cassert>
#include <vector>

namespace internal {

template <class T, class F>
void bitwise_butterfly(std::vector<T>& a, F f) {
    int n = int(a.size());
    assert(n == 0 || std::has_single_bit(unsigned(n)));
    for (int bit = 1; bit < n; bit *= 2) {
        for (int l = 0; l < n; l += bit * 2)
            for (int i = l; i < l + bit; ++i) f(a[i], a[i + bit]);
    }
}

}  // namespace internal

// 各集合について部分集合の総和を求める。inverse が真ならメビウス変換で元に戻す。
// 長さ n は 0 または 2 冪、途中の値も T に収まること。時間 O(n log(n+1))、追加空間 O(1)。
template <class T>
void subset_zeta_transform(std::vector<T>& a, bool inverse = false) {
    internal::bitwise_butterfly(a, [inverse](T& x, T& y) {
        if (inverse) y -= x;
        else y += x;
    });
}

// 同じ条件・計算量で、各集合について上位集合の総和またはその逆変換を求める。
template <class T>
void superset_zeta_transform(std::vector<T>& a, bool inverse = false) {
    internal::bitwise_butterfly(a, [inverse](T& x, T& y) {
        if (inverse) x -= y;
        else x += y;
    });
}

// XOR 用の Walsh–Hadamard 変換。a[i] を Σ_j (-1)^popcount(i & j) a[j] に置き換える。
// 長さ n は 0 または 2 冪。空なら何もしない。inverse が真なら変換後に n で割る。
// 符号付き整数では途中の値も T に収まり、逆変換時の除算はすべて割り切れること。
// ModInt での逆変換には n の逆元が必要。時間 O(n log(n+1))、追加空間 O(1)。
template <class T>
void xor_transform(std::vector<T>& a, bool inverse = false) {
    internal::bitwise_butterfly(a, [](T& x, T& y) {
        T diff = x - y;
        x += y;
        y = diff;
    });
    if (!inverse || a.empty()) return;
    int n = int(a.size());
    if constexpr (requires { T(n).inv(); }) {
        T inv = T(n).inv();
        for (T& v : a) v *= inv;
    } else {
        for (T& v : a) v /= n;
    }
}

// c[k] = Σ a[i] * b[j]（i | j = k）。長さ n は等しく 0 または 2 冪。空なら空配列。
// 以下の畳み込みは時間 O(n log(n+1))、追加空間 O(n)。変換途中の値も T に収まること。
template <class T>
std::vector<T> or_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size());
    auto x = a, y = b;
    subset_zeta_transform(x);
    subset_zeta_transform(y);
    for (int i = 0; i < int(x.size()); ++i) x[i] *= y[i];
    subset_zeta_transform(x, true);
    return x;
}

// i & j = k で集計する。入力条件は OR 畳み込みと同じ。
template <class T>
std::vector<T> and_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size());
    auto x = a, y = b;
    superset_zeta_transform(x);
    superset_zeta_transform(y);
    for (int i = 0; i < int(x.size()); ++i) x[i] *= y[i];
    superset_zeta_transform(x, true);
    return x;
}

// i ^ j = k で集計する。入力条件は OR と同じ。符号付き整数または奇数法の ModInt を使う。
template <class T>
std::vector<T> xor_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size());
    auto x = a, y = b;
    xor_transform(x);
    xor_transform(y);
    for (int i = 0; i < int(x.size()); ++i) x[i] *= y[i];
    xor_transform(x, true);
    return x;
}
