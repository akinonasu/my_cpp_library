#pragma once
#include <algorithm>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>
#include "suffix_array.hpp"

// 異なる空でない部分文字列を辞書順（符号なしバイト順）に扱う。構築後に元の文字列は保持しない。
// n+1 は int に収まること。構築 O(n log(n+1))、空間 O(n+1)。
// size は O(1)、kth は O(log(n+2))、count_by_length は時間・追加空間 O(n+1)。
struct DistinctSubstringIndex {
    explicit DistinctSubstringIndex(std::string_view s) : sa_(suffix_array(s)), prefix_(s.size() + 1) {
        auto lcp = lcp_array(s, sa_);
        for (int i = 0; i < int(sa_.size()); ++i) {
            // 直前の接尾辞との LCP より長い接頭辞だけが新たに加わる。
            int common = i ? lcp[i - 1] : 0;
            prefix_[i + 1] = prefix_[i] + int(s.size()) - sa_[i] - common;
        }
    }

    long size() const { return prefix_.back(); }

    // 0 始まりで k 番目の部分文字列が現れる区間 [l, r) を 1 つ返す。範囲外は {-1, -1}。
    std::pair<int, int> kth(long k) const {
        if (k < 0 || k >= size()) return {-1, -1};
        int i = int(std::upper_bound(prefix_.begin(), prefix_.end(), k) - prefix_.begin()) - 1;
        int r = int(sa_.size()) - int(prefix_[i + 1] - 1 - k);
        return {sa_[i], r};
    }

    // 結果の添字 d が長さ d の種類数。長さ 0 は常に 0。
    std::vector<int> count_by_length() const {
        int n = int(sa_.size());
        std::vector<int> count(n + 1);
        for (int i = 0; i < n; ++i) {
            int len = n - sa_[i], added = int(prefix_[i + 1] - prefix_[i]);
            ++count[len];
            --count[len - added];
        }
        for (int d = n; d > 0; --d) count[d - 1] += count[d];
        return count;
    }

    void dump() const {
#ifdef LOCAL
        // 辞書順に「接尾辞の開始位置:新たに加わる個数」を並べる。
        std::cerr << '[';
        for (int i = 0; i < int(sa_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << sa_[i] << ':' << prefix_[i + 1] - prefix_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<int> sa_;
    std::vector<long> prefix_;
};
