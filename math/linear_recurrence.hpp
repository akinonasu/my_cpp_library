#pragma once
#include <cassert>
#include <utility>
#include <vector>

// 初期値 a[0..k) と係数 c から a[n] を求める。a[i] = Σ c[j] * a[i-1-j] (0 <= j < k)。
// n >= 0、k >= 1、両配列は同じ長さ。T は積と和を扱え、途中の値も T に収まること。
// Kitamasa 法。時間 O(k^2 log(n+2))、追加空間 O(k)。除算は使わない。
template <class T>
T linear_recurrence(const std::vector<T>& initial, const std::vector<T>& c, long n) {
    int k = int(c.size());
    assert(n >= 0 && k > 0 && initial.size() == c.size());
    if (n < k) return initial[n];

    // x^k = c[0] x^(k-1) + ... + c[k-1] で次数を下げる。
    auto mul = [&](const std::vector<T>& a, const std::vector<T>& b) {
        std::vector<T> res(2 * k - 1, T(0));
        for (int i = 0; i < k; ++i)
            for (int j = 0; j < k; ++j) res[i + j] += a[i] * b[j];
        for (int i = 2 * k - 2; i >= k; --i)
            for (int j = 0; j < k; ++j) res[i - 1 - j] += res[i] * c[j];
        res.resize(k);
        return res;
    };

    std::vector<T> res(k, T(0)), x(k, T(0));
    res[0] = 1;
    if (k == 1) x[0] = c[0];
    else x[1] = 1;
    while (n > 0) {
        if (n & 1) res = mul(res, x);
        n >>= 1;
        if (n) x = mul(x, x);
    }
    T ans = 0;
    for (int i = 0; i < k; ++i) ans += res[i] * initial[i];
    return ans;
}

// 先頭 n 項から、それらを満たす最短の線形漸化式の係数を上と同じ順序で復元する。
// 素数法の ModInt などの体で使う。空列・全項 0 なら空配列。時間 O(n^2)、追加空間 O(n)。
template <class T>
std::vector<T> berlekamp_massey(const std::vector<T>& a) {
    std::vector<T> c{T(1)}, prev{T(1)};
    int k = 0, shift = 1;
    T last = 1;
    for (int i = 0; i < int(a.size()); ++i) {
        T diff = a[i];
        for (int j = 1; j <= k; ++j) diff += c[j] * a[i - j];
        if (diff == T(0)) {
            ++shift;
            continue;
        }
        // 前回次数を増やしたときの式をずらし、現在の誤差を打ち消す。
        auto old = c;
        T scale = diff / last;
        int need = int(prev.size()) + shift;
        if (int(c.size()) < need) c.resize(need, T(0));
        for (int j = 0; j < int(prev.size()); ++j) c[j + shift] -= scale * prev[j];
        if (k <= i - k) {
            k = i + 1 - k;
            prev = std::move(old);
            last = diff;
            shift = 1;
        } else {
            ++shift;
        }
    }
    std::vector<T> ans(k);
    for (int j = 0; j < k; ++j) ans[j] = -c[j + 1];
    return ans;
}
