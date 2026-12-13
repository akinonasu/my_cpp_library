#pragma once
#include <cassert>
#include <initializer_list>
#include <numeric>
#include <string_view>
#include <vector>
#include "../../math/convolution/convolution.hpp"

// パターンの wildcard（既定は '?'）だけが任意の 1 バイトに一致する。本文の同じ文字は通常の文字。
// 重なる一致も含む開始位置を昇順で返す。空パターンは 0 から n までの全境界に一致。
// 本文長 n、パターン長 m は int に収まり、0 < m <= n のとき n+m-1 <= 2^23。
// N = n+m+1 として時間 O(N log N)、追加空間 O(N)。
inline std::vector<int> wildcard_search(std::string_view text, std::string_view pattern, char wildcard = '?') {
    int n = int(text.size()), m = int(pattern.size());
    if (m > n) return {};
    if (!m) {
        std::vector<int> ans(long(n) + 1);
        std::iota(ans.begin(), ans.end(), 0L);
        return ans;
    }
    assert(long(n) + m - 1 <= (1 << 23));

    // 1 バイトを上下の 4 bit に分ける。各桁の平方差の総和は 225m 以下。
    // m <= 2^22 より 225m < 998244353。2 桁を合算せず別々に 0 判定するため衝突しない。
    std::vector<char> ok(n - m + 1, 1);
    for (int shift : {0, 4}) {
        auto digit = [&](char c) { return (static_cast<unsigned char>(c) >> shift) & 15; };
        // 固定文字だけで Σ(x-y)^2 = Σx² - 2Σxy + Σy² を評価する。
        std::vector<int> a(n), b(m);
        for (int i = 0; i < n; ++i) a[i] = digit(text[i]) * digit(text[i]);
        for (int i = 0; i < m; ++i) b[m - 1 - i] = pattern[i] != wildcard;
        auto sq = convolution(a, b);

        int fixed = 0;
        for (int i = 0; i < n; ++i) a[i] = digit(text[i]);
        for (int i = 0; i < m; ++i) {
            int y = pattern[i] == wildcard ? 0 : digit(pattern[i]);
            b[m - 1 - i] = y;
            fixed += y * y;
        }
        auto dot = convolution(a, b);
        for (int i = 0; i <= n - m; ++i) {
            int j = i + m - 1;
            if (sq[j] - 2 * dot[j] + fixed != 0) ok[i] = 0;
        }
    }
    std::vector<int> ans;
    for (int i = 0; i <= n - m; ++i)
        if (ok[i]) ans.push_back(i);
    return ans;
}
