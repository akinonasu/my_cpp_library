#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <string_view>
#include <vector>

namespace internal {
template <class Sequence>
bool is_subsequence_impl(const Sequence& pattern, const Sequence& text) {
    auto it = pattern.begin();
    for (const auto& x : text) {
        if (it == pattern.end()) break;
        if (x == *it) ++it;
    }
    return it == pattern.end();
}
} // namespace internal

// pattern が text の部分列かを判定する。空パターンは常に真。時間 O(|text|)、追加空間 O(1)。
inline bool is_subsequence(std::string_view pattern, std::string_view text) {
    return internal::is_subsequence_impl(pattern, text);
}

// 数列版。要素の比較には == のみを使う。
template <class T>
bool is_subsequence(const std::vector<T>& pattern, const std::vector<T>& text) {
    return internal::is_subsequence_impl(pattern, text);
}

// 長さ n（int に収まる）の同じ本文に対する部分列判定。各バイトの出現位置を昇順に記録する。
// 構築時間・空間 O(n+256)、next は O(log(n+1))、長さ m の contains は O(m log(n+1))。
struct SubsequenceIndex {
    explicit SubsequenceIndex(std::string_view text) : n_(int(text.size())) {
        for (int i = 0; i < n_; ++i) pos_[static_cast<unsigned char>(text[i])].push_back(i);
    }

    // [i, n) で最初に ch が現れる位置。なければ -1。
    int next(int i, char ch) const {
        assert(0 <= i && i <= n_);
        const auto& p = pos_[static_cast<unsigned char>(ch)];
        auto it = std::lower_bound(p.begin(), p.end(), i);
        return it == p.end() ? -1 : *it;
    }

    // 本文の繰り返しの [i, limit) から ch を k 個拾った直後の最小位置。足りなければ -1。
    // 0 <= i <= limit, 0 <= k。k=0 なら i、空本文で k>0 なら -1。時間 O(log(n+1))。
    long advance_periodic(long i, char ch, long k, long limit = std::numeric_limits<long>::max()) const {
        assert(0 <= i && i <= limit && k >= 0);
        if (k == 0) return i;
        if (k > limit - i) return -1;
        const auto& p = pos_[static_cast<unsigned char>(ch)];
        if (p.empty()) return -1;
        long m = long(p.size());
        auto it = std::lower_bound(p.begin(), p.end(), int(i % n_));
        __int128_t q = __int128_t(it - p.begin()) + k - 1;
        __int128_t end = (__int128_t(i / n_) + q / m) * n_ + p[int(q % m)] + 1;
        return end <= limit ? long(end) : -1;
    }

    bool contains(std::string_view pattern) const {
        int i = 0;
        for (char ch : pattern) {
            int j = next(i, ch);
            if (j == -1) return false;
            i = j + 1;
        }
        return true;
    }

    void dump() const {
#ifdef LOCAL
        for (int c = 0; c < 256; ++c) {
            if (pos_[c].empty()) continue;
            std::cerr << c << " [";
            for (int j = 0; j < int(pos_[c].size()); ++j) {
                if (j) std::cerr << ' ';
                std::cerr << pos_[c][j];
            }
            std::cerr << "]\n";
        }
#endif
    }

private:
    int n_;
    std::array<std::vector<int>, 256> pos_;
};

// 異なる空でない部分列の個数を正の mod で割った余り。時間 O(n+256)、追加空間 O(256)。
inline int count_distinct_subsequences(std::string_view s, int mod) {
    assert(mod > 0);
    std::array<int, 256> last{};
    int total = 1 % mod;  // 空列を含む
    for (unsigned char c : s) {
        int old = total;
        // c の前回出現時にも作れた部分列を除く。
        total = int((2L * total - last[c] + mod) % mod);
        last[c] = old;
    }
    return int((long(total) + mod - 1) % mod);
}

// 数列版。要素の大小で圧縮し、同値は !(a<b) && !(b<a) とする。
// 異なる空でない部分列の個数を正の mod で割った余り。
// 長さ n は int に収まること。時間 O(n log(n+1))、追加空間 O(n)。
template <class T>
int count_distinct_subsequences(const std::vector<T>& a, int mod) {
    assert(mod > 0 && a.size() <= std::numeric_limits<int>::max());
    int n = int(a.size());
    std::vector<int> order(n), id(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
    int kinds = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || a[order[i - 1]] < a[order[i]]) ++kinds;
        id[order[i]] = kinds - 1;
    }
    std::vector<int> last(kinds);
    int total = 1 % mod;
    for (int i : id) {
        long next = 2L * total - last[i];
        if (next < 0) next += mod;
        if (next >= mod) next -= mod;
        last[i] = total;
        total = int(next);
    }
    return total == 0 ? mod - 1 : total - 1;
}

// 長さ n の s の空でない部分文字列のうち、長さ m の t を部分列として含むものを数える。
// t が空なら全区間。時間 O(n + m + 一致する文字対の数 + 256)、追加空間 O(m+256)。
inline long count_substrings_containing_subsequence(std::string_view s, std::string_view t) {
    assert(s.size() <= std::numeric_limits<int>::max() && t.size() <= std::numeric_limits<int>::max());
    int n = int(s.size()), m = int(t.size());
    if (m > n) return 0;
    if (m == 0) return long(n) * (long(n) + 1) / 2;

    // 同じ位置を二度使わないよう、各文字の出現位置を降順に処理する。
    std::array<std::vector<int>, 256> pos;
    for (int j = m - 1; j >= 0; --j) {
        pos[static_cast<unsigned char>(t[j])].push_back(j);
    }

    // dp[j] は s[l, r+1) に t[0, j+1) を部分列として含む最大の左端 l（なければ -1）。
    std::vector<int> dp(m, -1);
    long ans = 0;

    for (int r = 0; r < n; ++r) {
        for (int j : pos[static_cast<unsigned char>(s[r])]) {
            dp[j] = (j == 0) ? r : dp[j - 1];
        }
        ans += dp[m - 1] + 1;
    }

    return ans;
}
