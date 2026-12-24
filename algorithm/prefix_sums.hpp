#pragma once
#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

// p[i] = value(0) + ... + value(i-1) となる長さ n+1 の累積和配列を返す。p[0] は T(0)。
// 0 <= n < INT_MAX。value(i) は i の昇順に各 1 回呼ぶ。n=0 では {T(0)} のみ。
// 各値を T に変換してから足す。変換と途中の和が T の表現範囲に収まること。
// value と加算・変換が O(1) なら時間 O(n+1)、結果を除く追加空間 O(1)。
template <class T = long, class F>
std::vector<T> prefix_sums(int n, F value) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
    std::vector<T> p;
    p.reserve(n + 1);
    p.push_back(T(0));
    for (int i = 0; i < n; ++i) p.push_back(p.back() + T(value(i)));
    return p;
}

// 入力配列 a の累積和。a の長さは INT_MAX 未満。既定では long に変換してから足す。
template <class T = long, class U>
std::vector<T> prefix_sums(const std::vector<U>& a) {
    assert(a.size() < static_cast<std::size_t>(std::numeric_limits<int>::max()));
    return prefix_sums<T>(int(a.size()), [&](int i) { return T(a[i]); });
}
