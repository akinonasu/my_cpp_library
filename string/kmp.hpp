#pragma once
#include <string_view>
#include <vector>

namespace internal {
template <class Sequence>
std::vector<int> kmp_prefix_function(const Sequence& s) {
    int n = int(s.size());
    std::vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && !(s[i] == s[j])) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

template <class Sequence>
std::vector<int> kmp_search_impl(const Sequence& text, const Sequence& pattern) {
    int n = int(text.size()), m = int(pattern.size());
    std::vector<int> ans;
    if (m == 0) {
        ans.push_back(0);
        for (int i = 0; i < n; ++i) ans.push_back(i + 1);
        return ans;
    }
    auto pi = internal::kmp_prefix_function(pattern);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && !(text[i] == pattern[j])) j = pi[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == m) {
            ans.push_back(i + 1 - m);
            j = pi[j - 1];
        }
    }
    return ans;
}

template <class Sequence>
std::vector<int> cyclic_match_positions_impl(const Sequence& period, const Sequence& pattern) {
    int n = int(period.size()), m = int(pattern.size());
    std::vector<int> ans;
    if (n == 0) return ans;
    if (m == 0) {
        ans.reserve(n);
        for (int i = 0; i < n; ++i) ans.push_back(i);
        return ans;
    }
    auto pi = internal::kmp_prefix_function(pattern);
    int j = 0, pos = 0;
    // 最後の開始位置 n-1 の一致を確認するまで、周期列を仮想的に読む。
    for (long i = 0; i < long(n) + m - 1; ++i) {
        const auto& x = period[pos];
        while (j > 0 && !(x == pattern[j])) j = pi[j - 1];
        if (x == pattern[j]) ++j;
        if (j == m) {
            ans.push_back(int(i + 1 - m));
            j = pi[j - 1];
        }
        if (++pos == n) pos = 0;
    }
    return ans;
}
} // namespace internal

// pi[i] は s[0, i+1) の接頭辞かつ接尾辞で、全体より短いものの最大長。
// 空なら空配列。時間 O(n)、結果を除く追加空間 O(1)。
inline std::vector<int> prefix_function(std::string_view s) {
    return internal::kmp_prefix_function(s);
}

// 長さ n の text で長さ m の pattern が始まる位置を重なりも含めて昇順に返す。
// 空パターンは 0 から n までの全位置に一致。n, m は int に収まること。
// 時間 O(n+m)（要素比較は O(1) とする）、結果を除く追加空間 O(m)。
inline std::vector<int> kmp_search(std::string_view text, std::string_view pattern) {
    return internal::kmp_search_impl(text, pattern);
}

// 同じ要素型の列も検索できる。要素の比較には等価性を表す == のみを使う。
template <class T>
std::vector<int> kmp_search(const std::vector<T>& text, const std::vector<T>& pattern) {
    return internal::kmp_search_impl(text, pattern);
}

// period を無限に繰り返した列で pattern が始まる位置を、最初の 1 周 [0, n) に限って昇順に返す。
// period が空なら空配列、pattern だけが空なら全 n 位置。重なりや複数周にまたがる一致も含む。
// 各列の長さ n, m は int に収まること。要素比較が O(1) なら時間 O(n+m)、結果を除く追加空間 O(m)。
inline std::vector<int> cyclic_match_positions(std::string_view period, std::string_view pattern) {
    return internal::cyclic_match_positions_impl(period, pattern);
}

template <class T>
std::vector<int> cyclic_match_positions(const std::vector<T>& period, const std::vector<T>& pattern) {
    return internal::cyclic_match_positions_impl(period, pattern);
}

// s[i] == s[i+p] が範囲内で常に成り立つ最小の正の周期 p。末尾の繰り返しは途中でもよい。
// 空なら 0。時間・追加空間 O(n)。
inline int minimum_period(std::string_view s) {
    return s.empty() ? 0 : int(s.size()) - prefix_function(s).back();
}
