#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

// min-plus 畳み込み c[k] = min_{i+j=k} (a[i] + b[j])。どちらかが空なら空配列。
// 共通条件: 長さ n+m-1 は int、各最小値は long に収まること。差分・候補の比較は 128 bit。

// a が凸（隣接差が広義単調増加）、b は任意。
// 時間 O(n + m log(n+m))、返り値を除く追加空間 O(log(n+m))。
inline std::vector<long> min_plus_convolution_convex_arbitrary(const std::vector<long>& a, const std::vector<long>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= std::numeric_limits<int>::max());
    int n = int(a.size()), m = int(b.size());
    std::vector<long> c(n - 1 + m);

    // a の凸性から、k が増えると最小値を取る最左の j は減らない。
    // [l,r) の答えを、b の候補 [lo,hi) から求める。
    auto solve = [&](auto& self, int l, int r, int lo, int hi) -> void {
        if (l == r) return;
        int k = std::midpoint(l, r);
        int best = std::max(lo, k + 1 - n);
        auto value = [&](int j) { return __int128_t(a[k - j]) + b[j]; };
        for (int j = best + 1; j < std::min(hi, k + 1); ++j)
            if (value(j) < value(best)) best = j;
        c[k] = long(value(best));
        self(self, l, k, lo, best + 1);
        self(self, k + 1, r, best, hi);
    };
    solve(solve, 0, int(c.size()), 0, m);
    return c;
}

// a, b がともに凸。両方の隣接差を小さい順にマージする。
// 時間 O(n+m)、返り値を除く追加空間 O(1)。
inline std::vector<long> min_plus_convolution_convex_convex(const std::vector<long>& a, const std::vector<long>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= std::numeric_limits<int>::max());
    int n = int(a.size()), m = int(b.size());
    std::vector<long> c(n - 1 + m);
    int i = 0, j = 0;
    c[0] = a[0] + b[0];
    while (i + 1 < n || j + 1 < m) {
        if (j + 1 == m || (i + 1 < n && __int128_t(a[i + 1]) - a[i] <= __int128_t(b[j + 1]) - b[j]))
            ++i;
        else
            ++j;
        c[i + j] = a[i] + b[j];
    }
    return c;
}

// a が凹（隣接差が広義単調減少）、b は任意。
// 時間 O(n + m log(n+1))、返り値を除く追加空間 O(min(n,m))。
inline std::vector<long> min_plus_convolution_concave_arbitrary(const std::vector<long>& a, const std::vector<long>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= std::numeric_limits<int>::max());
    int n = int(a.size()), m = int(b.size());
    std::vector<long> c(n - 1 + m, std::numeric_limits<long>::max());

    // b を長さ n 以下のブロックに分ける。先頭 n 項は候補が増えるだけで、残りも逆順なら同様。
    std::vector<std::pair<int, int>> st; // (候補 j, 最適区間の右端)
    auto prefix = [&](auto x, auto y, auto z, int width, int len) {
        st.clear();
        auto value = [&](int k, int j) { return __int128_t(x[k - j]) + y[j]; };
        for (int k = 0; k < len; ++k) {
            if (!st.empty() && st.back().second == k) st.pop_back();
            // 凹性により、新候補 j=k が既存の候補に勝てるのは先頭の区間だけ。
            if (k < width) {
                auto better = [&](int t) { return value(t, k) < value(t, st.back().first); };
                while (!st.empty() && better(st.back().second - 1)) st.pop_back();
                int l = k, r = st.empty() ? len : st.back().second;
                if (!st.empty()) {
                    while (l < r) {
                        int mid = std::midpoint(l, r);
                        if (better(mid))
                            l = mid + 1;
                        else
                            r = mid;
                    }
                }
                if (k < r) st.emplace_back(k, r);
            }
            auto best = value(k, st.back().first);
            if (best < z[k]) z[k] = long(best);
        }
    };
    for (int l = 0; l < m;) {
        int r = l + std::min(n, m - l);
        prefix(a.begin(), b.begin() + l, c.begin() + l, r - l, n);
        prefix(a.rbegin(), b.rbegin() + (m - r), c.rbegin() + (m - r), r - l, r - l - 1);
        l = r;
    }
    return c;
}
