#pragma once
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <utility>
#include <vector>

#include "../data_structure/sparse_table.hpp"

// 固定した無向木で、選択中の頂点集合の直径を管理する。初期状態は空、all_active なら全頂点。
// g は 1 <= n, 2n が int に収まる木。辺は int（重み 1）か {to, 非負の long} で、全ての距離が long に収まること。
// 構築・空間 O(n log(n+1))、set・toggle O(log(n+1))、get・diameter O(1)。
struct ActiveTreeDiameter {
    struct Result {
        long length = -1;
        int u = -1, v = -1;
    };

    template <class Edge>
    explicit ActiveTreeDiameter(const std::vector<std::vector<Edge>>& g, bool all_active = false)
        : n_(int(g.size())), in_(n_), depth_(n_), min_parent_(preorder(g)), data_(2 * n_) {
        if (!all_active) return;
        for (int i = 0; i < n_; ++i) data_[n_ + i] = {0, i, i};
        for (int i = n_ - 1; i > 0; --i) pull(i);
    }

    bool get(int v) const {
        assert(0 <= v && v < n_);
        return data_[n_ + v].u != -1;
    }

    void set(int v, bool active) {
        assert(0 <= v && v < n_);
        int i = n_ + v;
        data_[i] = active ? Result{0, v, v} : Result{};
        while ((i >>= 1) > 0) pull(i);
    }

    void toggle(int v) { set(v, !get(v)); }

    // 空なら {-1, -1, -1}、1 頂点なら {0, v, v}。2 頂点以上なら相異なる最遠対を 1 組返す。
    Result diameter() const { return data_[1]; }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int n_;
    std::vector<int> in_;
    std::vector<long> depth_;
    SparseMin<long> min_parent_;
    std::vector<Result> data_;

    static std::pair<int, long> unpack(int to) { return {to, 1}; }
    static std::pair<int, long> unpack(std::pair<int, long> edge) { return edge; }

    // DFS 行きがけ順に、各頂点の親までの根からの距離を並べる。
    template <class Edge>
    std::vector<long> preorder(const std::vector<std::vector<Edge>>& g) {
        assert(n_ > 0);
        std::vector<long> parent_depth(n_);
        std::vector<std::pair<int, int>> stack{{0, -1}};
        int pos = 0;
        while (!stack.empty()) {
            auto [v, p] = stack.back();
            stack.pop_back();
            in_[v] = pos++;
            if (p != -1) parent_depth[in_[v]] = depth_[p];
            for (const auto& e : g[v]) {
                auto [to, w] = unpack(e);
                if (to == p) continue;
                assert(0 <= to && to < n_ && w >= 0);
                depth_[to] = depth_[v] + w;
                stack.emplace_back(to, v);
            }
        }
        assert(pos == n_);
        return parent_depth;
    }

    long dist(int u, int v) const {
        int l = in_[u], r = in_[v];
        if (l > r) std::swap(l, r);
        // 異なる 2 頂点の間 (l, r] に現れる親のうち、最も浅いものが LCA。
        long d = min_parent_.prod(l + 1, r + 1);
        return (depth_[u] - d) + (depth_[v] - d);
    }

    void pull(int i) {
        auto a = data_[2 * i], b = data_[2 * i + 1];
        auto& best = data_[i];
        best = a.length >= b.length ? a : b;
        if (a.u == -1 || b.u == -1) return;

        // 任意の点からの最遠点は直径の両端のどちらかでよい。距離 0 の同点でも別々の頂点を選ぶ。
        for (int u : {a.u, a.v}) {
            for (int v : {b.u, b.v}) {
                long d = dist(u, v);
                if (d >= best.length) best = {d, u, v};
            }
        }
    }
};
