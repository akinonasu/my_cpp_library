#pragma once
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <string_view>
#include <vector>

// 長さ 64 バイト以下のパターンの近似検索。編集距離は挿入・削除・置換が各 1。
// text[l, r) と pattern の距離が k 以下となる l が存在する右端 r を昇順に返す。
// 空区間も許すため k >= pattern.size() なら 0 から n までの全境界。k >= 0、n は int に収まること。
// Myers 法。時間 O(n+256)、答えを除く追加空間 O(256)。
inline std::vector<int> approximate_search(std::string_view text, std::string_view pattern, int k) {
    assert(text.size() <= std::numeric_limits<int>::max() && pattern.size() <= 64 && k >= 0);
    int n = int(text.size()), m = int(pattern.size());
    std::vector<int> ans;
    if (k >= m) {
        ans.resize(long(n) + 1);
        std::iota(ans.begin(), ans.end(), 0L);
        return ans;
    }

    using Word = std::uint64_t;
    std::array<Word, 256> mask{};
    for (int j = 0; j < m; ++j) mask[static_cast<unsigned char>(pattern[j])] |= Word(1) << j;
    // DP のパターン方向の差が +1, -1 の位置をそれぞれ pos, neg に持つ。
    Word pos = ~Word(0), neg = 0, last = Word(1) << (m - 1);
    int dist = m;
    for (int i = 0; i < n; ++i) {
        Word eq = mask[static_cast<unsigned char>(text[i])];
        Word v = eq | neg, h = (((eq & pos) + pos) ^ pos) | eq;
        Word plus = neg | ~(h | pos), minus = h & pos;
        dist += int((plus & last) != 0) - int((minus & last) != 0);
        if (dist <= k) ans.push_back(i + 1);

        // 本文の任意の位置から開始できるよう、空パターンとの距離は常に 0。
        // 全文同士の編集距離と違い、plus の最下位ビットには 1 を立てない。
        plus <<= 1;
        pos = (minus << 1) | ~(v | plus);
        neg = plus & v;
    }
    return ans;
}
