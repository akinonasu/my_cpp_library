#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <span>
#include <vector>
#include "centroid_decomposition.hpp"

namespace internal::tree_distance_range {

// 各頂点の重心祖先・重心からの距離と、距離ごとの集計を置く連続区間を共有する。
struct Index {
    struct Entry {
        int all, sub, dist;
    };

    explicit Index(const std::vector<std::vector<int>>& g) {
        assert(g.size() < std::numeric_limits<int>::max());
        int n = int(g.size());
        auto cd = centroid_decomposition(g);
        start_.resize(n + 1);
        for (int v = 0; v < n; ++v) {
            long end = long(start_[v]) + cd.depth[v] + 1;
            assert(end <= std::numeric_limits<int>::max());
            start_[v + 1] = int(end);
        }
        paths_.resize(start_.back());

        struct Visit {
            int v, parent, dist;
        };
        std::vector<Visit> stack;
        std::vector<int> lengths;
        for (int c = 0; c < n; ++c) {
            int h = cd.depth[c], all = int(lengths.size()), far = 0;
            lengths.push_back(0);
            paths_[start_[c] + h] = {all, -1, 0};
            for (int s : g[c]) {
                // より浅い重心を除いた時点の成分だけを辿る。
                if (cd.depth[s] <= h) continue;
                int sub = int(lengths.size()), limit = 0;
                stack.push_back({s, c, 1});
                while (!stack.empty()) {
                    auto [v, parent, d] = stack.back();
                    stack.pop_back();
                    paths_[start_[v] + h] = {all, sub, d};
                    limit = std::max(limit, d);
                    for (int u : g[v])
                        if (u != parent && cd.depth[u] > h) stack.push_back({u, v, d + 1});
                }
                // 全体は距離 0、枝は距離 1 から始まる。途中の距離は必ず存在する。
                lengths.push_back(limit);
                far = std::max(far, limit);
            }
            lengths[all] = far + 1;
        }
        buckets_.reserve(lengths.size() + 1);
        for (int len : lengths) {
            long end = long(buckets_.back()) + len;
            assert(end <= std::numeric_limits<int>::max());
            buckets_.push_back(int(end));
        }
    }

    int size() const { return int(start_.size()) - 1; }
    int storage() const { return buckets_.back(); }
    int offset(int b) const { return buckets_[b]; }
    int length(int b) const { return buckets_[b + 1] - buckets_[b]; }

    std::span<const Entry> path(int v) const {
        assert(0 <= v && v < size());
        return std::span(paths_).subspan(start_[v], start_[v + 1] - start_[v]);
    }

    // 各バケット内で独立した Fenwick 木を構築する。
    template <class T>
    void build(std::vector<T>& bit) const {
        for (int b = 0; b + 1 < int(buckets_.size()); ++b) {
            int a = offset(b), n = length(b);
            for (int p = 0; p < n; ++p) {
                int parent = p | (p + 1);
                if (parent < n) bit[a + parent] += bit[a + p];
            }
        }
    }

    template <class T>
    void add(std::vector<T>& bit, int b, int p, T x) const {
        int a = offset(b), n = length(b);
        for (; p < n; p |= p + 1) bit[a + p] += x;
    }

    template <class T>
    T prefix(const std::vector<T>& bit, int b, int r) const {
        int a = offset(b);
        T ans{};
        for (; r > 0; r &= r - 1) ans += bit[a + r - 1];
        return ans;
    }

    template <class T>
    T sum(const std::vector<T>& bit, int b, long l, long r) const {
        int a = clamp(b, l), z = clamp(b, r);
        if (a == z) return T{};
        T ans = prefix(bit, b, z);
        ans -= prefix(bit, b, a);
        return ans;
    }

    template <class T>
    void add_interval(std::vector<T>& bit, int b, long l, long r, T x) const {
        int a = clamp(b, l), z = clamp(b, r);
        if (a == z) return;
        add(bit, b, a, x);
        add(bit, b, z, -x);
    }

   private:
    std::vector<int> start_, buckets_{0};
    std::vector<Entry> paths_;

    int clamp(int b, long x) const { return int(std::clamp(x, 0L, long(length(b)))); }
};

} // namespace internal::tree_distance_range

// 無向・重みなしの森での点加算と、距離が [l, r) の頂点の重みの和。別の木の頂点は含めない。
// 各辺を両方向に記録し、閉路・多重辺・自己ループは不可。initial は空（全て 0）または n 項。
// T は加減算可能で、T{} は零、途中の和も T に収まること。頂点数と内部配列の長さは int に収まること。
// 構築・空間 O(n log(n+2))、add・sum は O(log²(n+2))。距離の範囲は l <= r、空範囲の和は 0。
template <class T = long>
struct TreeDistanceRangeSum {
    explicit TreeDistanceRangeSum(const std::vector<std::vector<int>>& g, const std::vector<T>& initial = {})
        : index_(g), bit_(index_.storage()) {
        assert(initial.empty() || int(initial.size()) == index_.size());
        if (initial.empty()) return;
        for (int v = 0; v < index_.size(); ++v) {
            for (auto [all, sub, d] : index_.path(v)) {
                bit_[index_.offset(all) + d] += initial[v];
                if (sub != -1) bit_[index_.offset(sub) + d - 1] += initial[v];
            }
        }
        index_.build(bit_);
    }

    void add(int v, T delta) {
        for (auto [all, sub, d] : index_.path(v)) {
            index_.add(bit_, all, d, delta);
            if (sub != -1) index_.add(bit_, sub, d - 1, delta);
        }
    }

    T sum(int v, int l, int r) const {
        assert(l <= r);
        T ans{};
        for (auto [all, sub, d] : index_.path(v)) {
            long a = long(l) - d, b = long(r) - d;
            // 重心を通らない同じ枝の寄与は、下の重心で処理するので引く。
            ans += index_.sum(bit_, all, a, b);
            if (sub != -1) ans -= index_.sum(bit_, sub, a - 1, b - 1);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int v = 0; v < index_.size(); ++v) {
            if (v) std::cerr << ' ';
            std::cerr << sum(v, 0, 1);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    internal::tree_distance_range::Index index_;
    std::vector<T> bit_;
};

// 同じ条件の森で、距離が [l, r) の全頂点への加算と点取得。空範囲への加算は何もしない。
// T は上記に加えて符号反転が可能であること。構築・空間 O(n log(n+2))、add・get は O(log²(n+2))。
// 各重心の距離配列を差分列として持ち、距離区間加算を 2 点の更新にする。
template <class T = long>
struct TreeDistanceRangeAdd {
    explicit TreeDistanceRangeAdd(const std::vector<std::vector<int>>& g, const std::vector<T>& initial = {})
        : index_(g), bit_(index_.storage()), initial_(initial) {
        assert(initial.empty() || int(initial.size()) == index_.size());
    }

    void add(int v, int l, int r, T delta) {
        assert(l <= r);
        for (auto [all, sub, d] : index_.path(v)) {
            long a = long(l) - d, b = long(r) - d;
            index_.add_interval(bit_, all, a, b, delta);
            if (sub != -1) index_.add_interval(bit_, sub, a - 1, b - 1, delta);
        }
    }

    T get(int v) const {
        auto path = index_.path(v);
        T ans = initial_.empty() ? T{} : initial_[v];
        for (auto [all, sub, d] : path) {
            ans += index_.prefix(bit_, all, d + 1);
            if (sub != -1) ans -= index_.prefix(bit_, sub, d);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int v = 0; v < index_.size(); ++v) {
            if (v) std::cerr << ' ';
            std::cerr << get(v);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    internal::tree_distance_range::Index index_;
    std::vector<T> bit_, initial_;
};
