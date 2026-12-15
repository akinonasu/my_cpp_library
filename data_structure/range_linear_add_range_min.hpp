#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>
#include "../geometry/geometry.hpp"

// [l, r) に b*i+c を加算し、区間最小値を求める。i は配列全体での添字。
// 要素数 n は int、各要素は更新後も long に収まること。空区間の最小値は long の最大値。
// 構築・空間 O(n+1)、apply は O(√n+1)、prod は O(√n log(n+2)+1)、get は O(1)。
struct RangeLinearAddRangeMin {
    explicit RangeLinearAddRangeMin(const std::vector<long>& a) : a_(a), width_(1 + int(std::sqrt(static_cast<long double>(a.size())))) {
        blocks_.resize((a.size() + width_ - 1) / width_);
        for (int k = 0; k < int(blocks_.size()); ++k) rebuild(k);
    }

    void apply(int l, int r, long b, long c) {
        assert(0 <= l && l <= r && r <= int(a_.size()));
        if (l == r) return;
        for (int k = l / width_; k <= (r - 1) / width_; ++k) {
            auto& block = blocks_[k];
            int first = k * width_, last = end(k);
            // 一次式の加算は下側凸包の頂点を変えないので、全体なら係数だけを更新する。
            if (l <= first && last <= r && last - first > 1) {
                block.b += b;
                block.c += c;
                continue;
            }
            // 端のブロックだけ遅延分を反映して凸包を張り直す。
            for (int i = first; i < last; ++i) {
                __int128_t delta = l <= i && i < r ? __int128_t(b) * i + c : 0;
                a_[i] = long(value(block, i) + delta);
            }
            block.b = block.c = 0;
            rebuild(k);
        }
    }

    long prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= int(a_.size()));
        long ans = std::numeric_limits<long>::max();
        if (l == r) return ans;
        for (int k = l / width_; k <= (r - 1) / width_; ++k) {
            const auto& block = blocks_[k];
            int first = k * width_, last = end(k);
            if (l > first || r < last) {
                for (int i = std::max(l, first); i < std::min(r, last); ++i) ans = std::min(ans, value(block, i));
                continue;
            }
            // 下側凸包の辺の傾きは昇順。加算後に初めて下らなくなる辺を探す。
            const auto& h = block.hull;
            int lo = 0, hi = int(h.size()) - 1;
            while (lo < hi) {
                int m = (lo + hi) / 2;
                int x = h[m], y = h[m + 1];
                if (block.b * (y - x) < __int128_t(a_[x]) - a_[y])
                    lo = m + 1;
                else
                    hi = m;
            }
            ans = std::min(ans, value(block, h[lo]));
        }
        return ans;
    }

    long get(int i) const {
        assert(0 <= i && i < int(a_.size()));
        return value(blocks_[i / width_], i);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(a_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Block {
        __int128_t b = 0, c = 0;
        std::vector<int> hull;
    };
    std::vector<long> a_;
    int width_;
    std::vector<Block> blocks_;

    int end(int k) const { return k * width_ + std::min(width_, int(a_.size()) - k * width_); }
    long value(const Block& block, int i) const { return long(a_[i] + block.b * i + block.c); }

    void rebuild(int k) {
        auto& h = blocks_[k].hull;
        h.clear();
        for (int i = k * width_; i < end(k); ++i) {
            while (h.size() >= 2) {
                int x = h[h.size() - 2], y = h.back();
                if (cross_wide({x, a_[x]}, {y, a_[y]}, {i, a_[i]}) > 0) break;
                h.pop_back();
            }
            h.push_back(i);
        }
    }
};
