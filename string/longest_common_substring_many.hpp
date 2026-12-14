#pragma once
#include <algorithm>
#include <deque>
#include <string>
#include <utility>
#include <vector>
#include "suffix_array.hpp"

// 全ての文字列に連続して現れる最長の部分文字列を 1 つ選び、{長さ, 各文字列での開始位置} を返す。
// 0 本なら {0, {}}、1 本なら全体。長さ 0 のとき各開始位置は 0。全バイトを使用可能。
// N = 文字数の合計 + 文字列の本数。N+1 は int に収まること。時間 O(N log(N+1))、空間 O(N)。
inline std::pair<int, std::vector<int>> longest_common_substring_many(
    const std::vector<std::string>& texts) {
    int k = int(texts.size());
    if (k == 0) return {0, {}};
    if (k == 1) return {int(texts[0].size()), {0}};
    std::vector<int> offset(k + 1), pos(k);
    for (int i = 0; i < k; ++i) {
        if (texts[i].empty()) return {0, std::move(pos)};
        offset[i + 1] = offset[i] + int(texts[i].size()) + 1;
    }
    int n = offset[k];
    std::vector<int> a(n, 1), owner(n);
    for (int i = 0; i < k; ++i) {
        int j = offset[i];
        for (unsigned char c : texts[i]) {
            a[j] = c + 2;
            owner[j++] = i;
        }
    }
    auto sa = internal::suffix_array_doubling(a);
    auto lcp = internal::suffix_lcp_array(a, sa);
    // 先頭 k 個は区切りから始まる接尾辞。残りを走査し、全ての入力を含む窓を縮める。
    std::vector<int> count(k);
    std::deque<int> mins;
    int kinds = 0, best = 0, left = 0, right = 0;
    for (int l = k, r = k; r < n; ++r) {
        if (count[owner[sa[r]]]++ == 0) ++kinds;
        if (l < r) {
            while (!mins.empty() && lcp[mins.back()] >= lcp[r - 1]) mins.pop_back();
            mins.push_back(r - 1);
        }
        while (kinds == k) {
            int x = sa[l], id = owner[x];
            // 共通の区切りまで一致しても、窓の先頭の残り文字数で打ち切ればよい。
            int len = std::min(lcp[mins.front()], offset[id + 1] - 1 - x);
            if (len > best) {
                best = len;
                left = l;
                right = r + 1;
            }
            if (mins.front() == l) mins.pop_front();
            if (--count[id] == 0) --kinds;
            ++l;
        }
    }
    for (int i = left; i < right; ++i) {
        int id = owner[sa[i]];
        pos[id] = sa[i] - offset[id];
    }
    return {best, std::move(pos)};
}
