#pragma once
#include <cassert>
#include <iostream>
#include <map>
#include <utility>
#include <vector>
#include "../../data_structure/unionfind/rollback_parity_unionfind.hpp"

// 無向多重グラフに辺を追加・削除し、各時点で全体または指定頂点の成分の二部性を一括判定。
// n 頂点、初期辺を含む追加回数 m、問い合わせ数 q は int に収まること。自己ループは矛盾。
// 空の構築 O(1)、隣接リストからは O(n + m log(m+2))。保持空間 O(m+q)。
// 辺の追加・削除は償却 O(log(m+2))、問い合わせ登録は償却 O(1) で回答の添字を返す。
// solve は時間 O(n + (m log(q+2) + q) log(n+2))、追加空間 O(n + m log(q+2) + q)。
struct OfflineDynamicBipartiteness {
    explicit OfflineDynamicBipartiteness(int n) : n_(n) { assert(n >= 0); }

    // 各辺を両端に 1 回ずつ記録する。自己ループは同じ行に 2 回。
    explicit OfflineDynamicBipartiteness(const std::vector<std::vector<int>>& g)
        : OfflineDynamicBipartiteness(int(g.size())) {
        for (int u = 0; u < n_; ++u) {
            int loops = 0;
            for (int v : g[u]) {
                assert(0 <= v && v < n_);
                if (u < v) add_edge(u, v);
                if (u == v) ++loops;
            }
            assert(loops % 2 == 0);
            for (int i = 0; i < loops / 2; ++i) add_edge(u, u);
        }
    }

    void add_edge(int u, int v) {
        auto& info = active_[edge(u, v)];
        if (info.count++ == 0) info.start = int(queries_.size());
    }

    // 1 本だけ削除。存在しなければ何もせず false。
    bool remove_edge(int u, int v) {
        auto it = active_.find(edge(u, v));
        if (it == active_.end()) return false;
        if (--it->second.count == 0) {
            int l = it->second.start, r = int(queries_.size());
            if (l < r) closed_.push_back({l, r, it->first});
            active_.erase(it);
        }
        return true;
    }

    int query_all() { return append(-1); }
    int query_component(int u) {
        assert(0 <= u && u < n_);
        return append(u);
    }

    // 登録順に二部なら 1、そうでなければ 0。空グラフも二部。操作を追加して再実行可。
    std::vector<int> solve() const {
        int q = int(queries_.size());
        if (q == 0) return {};
        std::vector<std::vector<Edge>> seg(2L * q);
        // 辺が 1 本以上存在する問い合わせ区間 [l, r) を分解する。
        auto put = [&](long l, long r, Edge e) {
            for (l += q, r += q; l < r; l /= 2, r /= 2) {
                if (l & 1) seg[l++].push_back(e);
                if (r & 1) seg[--r].push_back(e);
            }
        };
        for (auto [l, r, e] : closed_) put(l, r, e);
        for (auto [e, info] : active_) put(info.start, q, e);

        RollbackParityUnionFind uf(n_);
        std::vector<int> ans(q);
        auto dfs = [&](auto& self, long k) -> void {
            int t = uf.snapshot();
            for (auto [u, v] : seg[k]) uf.merge(u, v, 1);  // 各辺の両端は異色
            if (k < q) {
                self(self, 2 * k);
                self(self, 2 * k + 1);
            } else {
                int i = int(k - q), v = queries_[i];
                ans[i] = v == -1 ? uf.consistent() : uf.consistent(v);
            }
            uf.rollback(t);
        };
        dfs(dfs, 1);
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        for (auto [e, info] : active_)
            std::cerr << '(' << e.first << ", " << e.second << ") x " << info.count << '\n';
#endif
    }

   private:
    using Edge = std::pair<int, int>;
    struct Active {
        int start = 0, count = 0;
    };
    struct Interval {
        int l, r;
        Edge e;
    };
    int n_;
    std::map<Edge, Active> active_;
    std::vector<Interval> closed_;
    std::vector<int> queries_;

    Edge edge(int u, int v) const {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        if (u > v) std::swap(u, v);
        return {u, v};
    }

    int append(int u) {
        int i = int(queries_.size());
        queries_.push_back(u);
        return i;
    }
};
