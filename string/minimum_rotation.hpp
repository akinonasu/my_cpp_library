#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace internal {
template <class F>
int minimum_rotation_index_impl(int n, F get) {
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        const auto& a = get((long(i) + k) % n);
        const auto& b = get((long(j) + k) % n);
        bool left_is_less = a < b;
        if (!left_is_less && !(b < a)) {
            ++k;
            continue;
        }
        // 大きい側は、先頭を 0～k 文字進めても小さい側の対応位置に負ける。
        int& loser = left_is_less ? j : i;
        loser += std::min(k + 1, n - loser);
        if (i == j) ++loser;
        k = 0;
    }
    return std::min(i, j);
}
} // namespace internal

// 辞書順最小の巡回シフトの開始位置。同率なら最小の位置、空なら 0。長さ n は int に収まること。
// 文字列は符号なしバイト順。時間 O(n)、追加空間 O(1)。
inline int minimum_rotation_index(std::string_view s) {
    return internal::minimum_rotation_index_impl(int(s.size()), [&](int i) { return static_cast<unsigned char>(s[i]); });
}

// 整数列などの vector 版。要素の < は狭義弱順序であること。比較 O(1) なら時間 O(n)、追加空間 O(1)。
template <class T>
int minimum_rotation_index(const std::vector<T>& a) {
    return internal::minimum_rotation_index_impl(int(a.size()), [&](int i) -> decltype(auto) { return a[i]; });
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

// 最小の開始位置から並べた配列を返す。入力は変更しない。整数列では時間 O(n)、結果を除く追加空間 O(1)。
template <class T>
std::vector<T> minimum_rotation(const std::vector<T>& a) {
    int i = minimum_rotation_index(a);
    std::vector<T> ans;
    ans.reserve(a.size());
    ans.insert(ans.end(), a.begin() + i, a.end());
    ans.insert(ans.end(), a.begin(), a.begin() + i);
    return ans;
}
