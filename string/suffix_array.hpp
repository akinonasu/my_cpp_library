#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace internal {

// 初期の文字順位は 1～257。文字列の外側だけを順位 0 として扱う。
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

// sa = suffix_array(s) とする。sa[i] と sa[i+1] から始まる接尾辞の最長共通接頭辞長を返す。
// 長さ 0, 1 なら空配列。時間・追加空間 O(n)。
inline std::vector<int> lcp_array(std::string_view s, const std::vector<int>& sa) {
    return internal::suffix_lcp_array(s, sa);
}

// sa = suffix_array(s) のうち、pattern で始まる接尾辞の添字区間 [l, r) を返す。
// 空パターンなら [0, n)、一致なしなら l == r。時間 O((|pattern|+1) log(n+1))、追加空間 O(1)。
inline std::pair<int, int> suffix_array_range(std::string_view s, const std::vector<int>& sa,
                                             std::string_view pattern) {
    assert(s.size() == sa.size());
    auto bound = [&](bool upper) {
        int l = 0, r = int(sa.size());
        while (l < r) {
            int mid = std::midpoint(l, r);
            int cmp = s.substr(sa[mid], pattern.size()).compare(pattern);
            if (cmp < 0 || (upper && cmp == 0)) l = mid + 1;
            else r = mid;
        }
        return l;
    };
    return {bound(false), bound(true)};
}

// 異なる空でない部分文字列の個数。時間 O(n log(n+1))、追加空間 O(n)。
inline long count_distinct_substrings(std::string_view s) {
    long n = long(s.size());
    long ans = n * (n + 1) / 2;
    for (int h : lcp_array(s, suffix_array(s))) ans -= h;
    return ans;
}

// 連続する最長共通部分文字列を 1 つ返す。共通の文字がなければ空文字列。
// N = |s| + |t| + 1 として N+1 が int に収まること。時間 O(N log N)、追加空間 O(N)。
inline std::string longest_common_substring(std::string_view s, std::string_view t) {
    std::vector<int> a;
    a.reserve(s.size() + t.size() + 1);
    for (unsigned char c : s) a.push_back(c + 2);
    a.push_back(1);  // どの入力バイトとも異なる区切り
    for (unsigned char c : t) a.push_back(c + 2);
    auto sa = internal::suffix_array_doubling(a);
    auto lcp = internal::suffix_lcp_array(a, sa);
    int n = int(s.size()), pos = 0, len = 0;
    for (int i = 0; i < int(lcp.size()); ++i) {
        int x = sa[i], y = sa[i + 1];
        if ((x < n) == (y < n) || lcp[i] <= len) continue;
        pos = std::min(x, y);
        len = lcp[i];
    }
    return std::string(s.substr(pos, len));
}
