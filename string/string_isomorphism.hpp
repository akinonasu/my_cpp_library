#pragma once
#include <array>
#include <map>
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

// 数列の値を初出順に 0, 1, ... と番号付けする（大小順の座標圧縮とは異なる）。
// < で同値な要素は同じ番号。異なる値が d 種類なら時間 O(n log(d+2))、結果を除く追加空間 O(d)。
template <class T>
std::vector<int> string_pattern(const std::vector<T>& a) {
    std::map<T, int> id;
    std::vector<int> pattern;
    pattern.reserve(a.size());
    for (const auto& x : a) {
        auto it = id.try_emplace(x, int(id.size())).first;
        pattern.push_back(it->second);
    }
    return pattern;
}

// 各列内で値の一致する位置関係がすべて等しいか。要素型は異なってもよい。
// 長さ n、異なる値が最大 d 種類なら時間 O(n log(d+2))、追加空間 O(d)。
template <class T, class U>
bool is_string_isomorphic(const std::vector<T>& a, const std::vector<U>& b) {
    if (a.size() != b.size()) return false;
    std::map<T, int> first_a;
    std::map<U, int> first_b;
    for (int i = 0; i < int(a.size()); ++i) {
        int ia = first_a.try_emplace(a[i], i).first->second;
        int ib = first_b.try_emplace(b[i], i).first->second;
        if (ia != ib) return false;
    }
    return true;
}
