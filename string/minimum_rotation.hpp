#pragma once
#include <algorithm>
#include <string>
#include <string_view>

// 辞書順最小の巡回シフトの開始位置を返す。文字は符号なしバイト順。同率なら最小の位置、空なら 0。
// 長さ n に対して時間 O(n)、追加空間 O(1)。
inline int minimum_rotation_index(std::string_view s) {
    int n = int(s.size());
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        unsigned char a = s[(long(i) + k) % n], b = s[(long(j) + k) % n];
        if (a == b) {
            ++k;
            continue;
        }
        // 大きい側は、先頭を 0～k 文字進めても小さい側の対応位置に負ける。
        int& loser = a > b ? i : j;
        loser += std::min(k + 1, n - loser);
        if (i == j) ++loser;
        k = 0;
    }
    return std::min(i, j);
}

// 辞書順最小の巡回シフト。空なら空文字列。時間 O(n)、結果を除く追加空間 O(1)。
inline std::string minimum_rotation(std::string_view s) {
    int i = minimum_rotation_index(s);
    std::string ans;
    ans.reserve(s.size());
    ans += s.substr(i);
    ans += s.substr(0, i);
    return ans;
}
