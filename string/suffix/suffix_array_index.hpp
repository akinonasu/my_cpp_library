#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "suffix_array.hpp"
#include "../../data_structure/sparse_table/sparse_table.hpp"

// 静的な文字列の接尾辞配列と LCP の区間最小値。辞書順は符号なしバイト順。
// 本文長 n は n+1 が int に収まること。本文をコピーし、構築時間・空間 O((n+1) log(n+2))。
// 長さ m のパターンの equal_range は O(m+log(n+2))、他の問い合わせは O(1)。
struct SuffixArrayIndex {
    explicit SuffixArrayIndex(std::string_view s)
        : text_(s), sa_(suffix_array(s)), rank_(s.size()), rmq_(lcp_array(s, sa_)) {
        for (int i = 0; i < int(sa_.size()); ++i) rank_[sa_[i]] = i;
    }

    // 空でない接尾辞だけを辞書順に並べた開始位置の配列。
    const std::vector<int>& sa() const { return sa_; }

    // i, j から始まる接尾辞の最長共通接頭辞長。末尾 n を指定すると 0。
    int lcp(int i, int j) const {
        int n = int(text_.size());
        assert(0 <= i && i <= n && 0 <= j && j <= n);
        if (i == n || j == n) return 0;
        if (i == j) return n - i;
        int a = rank_[i], b = rank_[j];
        return rmq_.prod(std::min(a, b), std::max(a, b));
    }

    // 部分文字列 [l, r) と [a, b) の比較。小さい・等しい・大きいを -1, 0, 1 で返す。
    int compare(int l, int r, int a, int b) const {
        assert(0 <= l && l <= r && r <= int(text_.size()));
        assert(0 <= a && a <= b && b <= int(text_.size()));
        int h = std::min({lcp(l, a), r - l, b - a});
        if (h == r - l || h == b - a) return (r - l > b - a) - (r - l < b - a);
        return static_cast<unsigned char>(text_[l + h]) < static_cast<unsigned char>(text_[a + h]) ? -1 : 1;
    }

    // pattern で始まる接尾辞の sa() 上の区間 [l, r)。空パターンなら [0, n)。
    std::pair<int, int> equal_range(std::string_view pattern) const {
        auto bound = [&](bool upper) {
            int l = 0, r = int(sa_.size()), best = 0, h = 0;
            while (l < r) {
                int mid = std::midpoint(l, r);
                // 最も長く一致した接尾辞と h 文字未満で異なるなら順位だけで比較できる。
                if (h && lcp(sa_[mid], sa_[best]) < h) {
                    if (mid < best) l = mid + 1;
                    else r = mid;
                    continue;
                }
                best = mid;
                std::string_view s = std::string_view(text_).substr(sa_[mid]);
                while (h < int(s.size()) && unsigned(h) < pattern.size() && s[h] == pattern[h]) ++h;
                bool less = unsigned(h) == pattern.size() ? upper :
                    h == int(s.size()) || static_cast<unsigned char>(s[h]) < static_cast<unsigned char>(pattern[h]);
                if (less) l = mid + 1;
                else r = mid;
            }
            return l;
        };
        return {bound(false), bound(true)};
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(sa_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << sa_[i];
        }
        std::cerr << "]\n";
#endif
    }

private:
    std::string text_;
    std::vector<int> sa_, rank_;
    SparseMin<int> rmq_;
};
