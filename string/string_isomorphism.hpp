#pragma once
#include <array>
#include <string_view>
#include <vector>

// 初出順に文字を 0, 1, ... に置き換える。例 "abac" は {0, 1, 0, 2}。空なら空配列。
// 時間 O(n+256)、結果を除く追加空間 O(256)。
inline std::vector<int> string_pattern(std::string_view s) {
    std::array<int, 256> id;
    id.fill(-1);
    std::vector<int> pattern;
    pattern.reserve(s.size());
    int next = 0;
    for (unsigned char c : s) {
        if (id[c] == -1) id[c] = next++;
        pattern.push_back(id[c]);
    }
    return pattern;
}

// 文字の一対一の置換で s を t に変換できるか。空同士は真。時間 O(n+256)、追加空間 O(256)。
inline bool is_string_isomorphic(std::string_view s, std::string_view t) {
    if (s.size() != t.size()) return false;
    // 対応する文字の直前の出現位置が毎回一致すれば、同じ文字の位置関係は等しい。
    std::array<int, 256> a{}, b{};
    for (int i = 0; i < int(s.size()); ++i) {
        unsigned char x = s[i], y = t[i];
        if (a[x] != b[y]) return false;
        a[x] = b[y] = i + 1;
    }
    return true;
}
