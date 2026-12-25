#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "../algorithm/coordinate_compress.hpp"

namespace internal {

// 初期順位は 1～max(n, 257)。列の外側だけを順位 0 として扱う。
inline std::vector<int> suffix_array_doubling(std::vector<int> rank) {
    int n = int(rank.size());
    if (n == 0) return {};
    std::vector<int> sa(n), order(n), count(std::max(n, 257) + 1);
    auto sort_by_rank = [&] {
        std::fill(count.begin(), count.end(), 0);
        for (int r : rank) ++count[r];
        for (int i = 1; i < int(count.size()); ++i) count[i] += count[i - 1];
        for (int i = n - 1; i >= 0; --i) {
            int v = order[i];
            sa[--count[rank[v]]] = v;
        }
    };
    std::iota(order.begin(), order.end(), 0);
    sort_by_rank();
    for (int k = 1; k < n; k *= 2) {
        // 後半 k 文字の順位順に並べ、前半 k 文字の順位で安定ソートする。
        int p = 0;
        for (int i = n - k; i < n; ++i) order[p++] = i;
        for (int i : sa) {
            if (i >= k) order[p++] = i - k;
        }
        sort_by_rank();
        auto second = [&](int i) { return i < n - k ? rank[i + k] : 0; };
        int classes = 1;
        order[sa[0]] = 1;
        for (int i = 1; i < n; ++i) {
            int x = sa[i - 1], y = sa[i];
            if (rank[x] != rank[y] || second(x) != second(y)) ++classes;
            order[y] = classes;
        }
        if (classes == n) break;
        rank.swap(order);
    }
    return sa;
}

template <class T>
std::vector<int> suffix_lcp_array(const T& s, const std::vector<int>& sa) {
    int n = int(s.size());
    assert(int(sa.size()) == n);
    if (n == 0) return {};
    std::vector<int> rank(n), lcp(n - 1);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (h > 0) --h;
        if (rank[i] == 0) continue;
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
        lcp[rank[i] - 1] = h;
    }
    return lcp;
}

}  // namespace internal

// 空でない接尾辞の開始位置を辞書順（符号なしバイト順）に返す。空なら空配列。n+1 は int に収まること。
// ダブリングと計数ソートで時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<int> suffix_array(std::string_view s) {
    std::vector<int> rank;
    rank.reserve(s.size());
    for (unsigned char c : s) rank.push_back(c + 1);
    return internal::suffix_array_doubling(std::move(rank));
}

// 数列の接尾辞を要素の < による辞書順に並べる。負数や大きな値も事前の圧縮は不要。
// n+1 は int に収まること。要素の比較・コピーが O(1) なら、座標圧縮込みで時間 O(n log(n+1))、空間 O(n)。
template <class T>
std::vector<int> suffix_array(const std::vector<T>& a) {
    auto rank = coordinate_compress(a).first;
    for (int& x : rank) ++x;  // 順位 0 は列の外側のために残す。
    return internal::suffix_array_doubling(std::move(rank));
}

// sa = suffix_array(s) とする。sa[i] と sa[i+1] から始まる接尾辞の最長共通接頭辞長を返す。
// 長さ 0, 1 なら空配列。時間・追加空間 O(n)。
inline std::vector<int> lcp_array(std::string_view s, const std::vector<int>& sa) {
    return internal::suffix_lcp_array(s, sa);
}

// 数列版。sa = suffix_array(a) とし、== は < による同値と一致すること。時間・空間 O(n)。
template <class T>
std::vector<int> lcp_array(const std::vector<T>& a, const std::vector<int>& sa) {
    return internal::suffix_lcp_array(a, sa);
}

namespace internal {
template <class F>
std::pair<int, int> suffix_array_prefix_range(int n, F compare) {
    auto bound = [&](bool upper) {
        int l = 0, r = n;
        while (l < r) {
            int mid = std::midpoint(l, r);
            int cmp = compare(mid);
            if (cmp < 0 || (upper && cmp == 0)) l = mid + 1;
            else r = mid;
        }
        return l;
    };
    return {bound(false), bound(true)};
}
} // namespace internal

// sa = suffix_array(s) のうち、pattern で始まる接尾辞の添字区間 [l, r) を返す。
// 空パターンなら [0, n)、一致なしなら l == r。時間 O((|pattern|+1) log(n+1))、追加空間 O(1)。
inline std::pair<int, int> suffix_array_range(std::string_view s, const std::vector<int>& sa,
                                             std::string_view pattern) {
    assert(s.size() == sa.size());
    return internal::suffix_array_prefix_range(int(sa.size()), [&](int i) {
        return s.substr(sa[i], pattern.size()).compare(pattern);
    });
}

// 数列版。pattern と同じ長さまでの接頭辞を要素の < で比較する。空パターンなら [0, n)。
template <class T>
std::pair<int, int> suffix_array_range(const std::vector<T>& a, const std::vector<int>& sa,
                                       const std::vector<T>& pattern) {
    assert(a.size() == sa.size());
    return internal::suffix_array_prefix_range(int(sa.size()), [&](int i) {
        int start = sa[i];
        int m = int(std::min(a.size() - start, pattern.size()));
        for (int j = 0; j < m; ++j) {
            if (a[start + j] < pattern[j]) return -1;
            if (pattern[j] < a[start + j]) return 1;
        }
        return static_cast<std::size_t>(m) < pattern.size() ? -1 : 0;
    });
}

namespace internal {
template <class Sequence>
long suffix_count_distinct_substrings(const Sequence& s) {
    long n = long(s.size());
    long ans = n * (n + 1) / 2;
    for (int h : lcp_array(s, suffix_array(s))) ans -= h;
    return ans;
}
} // namespace internal

// 異なる空でない部分文字列・連続部分列の個数。時間 O(n log(n+1))、追加空間 O(n)。
inline long count_distinct_substrings(std::string_view s) {
    return internal::suffix_count_distinct_substrings(s);
}

template <class T>
long count_distinct_substrings(const std::vector<T>& a) {
    return internal::suffix_count_distinct_substrings(a);
}

namespace internal {
// 1 は区切り、入力要素の順位は 2 以上。左列の開始位置と一致長を返す。
inline std::pair<int, int> suffix_longest_common_segment(const std::vector<int>& a, int n) {
    auto sa = internal::suffix_array_doubling(a);
    auto lcp = internal::suffix_lcp_array(a, sa);
    int pos = 0, len = 0;
    for (int i = 0; i < int(lcp.size()); ++i) {
        int x = sa[i], y = sa[i + 1];
        if ((x < n) == (y < n) || lcp[i] <= len) continue;
        pos = std::min(x, y);
        len = lcp[i];
    }
    return {pos, len};
}
} // namespace internal

// 連続する最長共通部分文字列を 1 つ返す。共通の文字がなければ空文字列。
// N = |s| + |t| + 1 として N+1 が int に収まること。時間 O(N log N)、追加空間 O(N)。
inline std::string longest_common_substring(std::string_view s, std::string_view t) {
    std::vector<int> a;
    a.reserve(s.size() + t.size() + 1);
    for (unsigned char c : s) a.push_back(c + 2);
    a.push_back(1);  // どの入力バイトとも異なる区切り
    for (unsigned char c : t) a.push_back(c + 2);
    auto [pos, len] = internal::suffix_longest_common_segment(a, int(s.size()));
    return std::string(s.substr(pos, len));
}

// 両方の数列に連続して現れる最長の部分列を 1 つ返す。共通要素がなければ空列。
// 両列をまとめて座標圧縮し、入力値に衝突する番兵を使わない。時間 O(N log N)、空間 O(N)。
template <class T>
std::vector<T> longest_common_substring(const std::vector<T>& s, const std::vector<T>& t) {
    if (s.empty() || t.empty()) return {};
    std::vector<T> joined;
    joined.reserve(s.size() + t.size());
    joined.insert(joined.end(), s.begin(), s.end());
    joined.insert(joined.end(), t.begin(), t.end());
    auto rank = coordinate_compress(joined).first;
    for (int& x : rank) x += 2;
    rank.insert(rank.begin() + s.size(), 1);
    auto [pos, len] = internal::suffix_longest_common_segment(rank, int(s.size()));
    return std::vector<T>(s.begin() + pos, s.begin() + pos + len);
}
