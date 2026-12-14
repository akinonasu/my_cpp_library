#pragma once
#include <cassert>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

// 無向多重グラフの辺追加・削除と連結性の問い合わせを順に登録し、solve() で一括処理する。
// 頂点は [0, n)。自己ループ可。m は初期辺を含む追加回数、q は問い合わせ数（ともに int の範囲）。
// 空の構築 O(1)、隣接リストからの構築 O(n + m log(m+2))、保持空間 O(m+q)。
// 辺の追加・削除は償却 O(log(m+2))、問い合わせ登録は償却 O(1)。各 query_* は答えの添字を返す。
// solve は時間 O(n + (m log(q+2) + q) log(n+2))、追加空間 O(n + m log(q+2) + q)。
struct OfflineDynamicConnectivity {
    explicit OfflineDynamicConnectivity(int n) : n_(n) { assert(n >= 0); }

    // 無向辺は両端に 1 回ずつ記録する（自己ループは同じ行に 2 回）。
    explicit OfflineDynamicConnectivity(const std::vector<std::vector<int>>& g)
        : OfflineDynamicConnectivity(int(g.size())) {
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
        auto& e = active_[edge(u, v)];
        if (e.count++ == 0) e.start = int(queries_.size());
    }

    // 1 本だけ削除。存在しなければ何もせず false を返す。
    bool remove_edge(int u, int v) {
        auto it = active_.find(edge(u, v));
        if (it == active_.end()) return false;
        if (--it->second.count == 0) {
            int l = it->second.start, r = int(queries_.size());
            if (u != v && l < r) closed_.push_back({l, r, it->first});
            active_.erase(it);
        }
        return true;
    }

    // 連結なら 1、非連結なら 0。
    int query_same(int u, int v) {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        return append(u, v);
    }

    // u の連結成分の頂点数。
    int query_size(int u) {
        assert(0 <= u && u < n_);
        return append(u, -1);
    }

    // 連結成分の個数。頂点数が 0 なら 0。
    int query_count() { return append(-1, -1); }

    // 登録順に全回答を返す。問い合わせがなければ空。操作を追加して再実行してもよい。
    std::vector<int> solve() const {
        int q = int(queries_.size());
        if (!q) return {};

        // 問い合わせだけを時刻とし、各辺が 1 本以上ある区間 [l, r) を分解する。
        std::vector<std::vector<Edge>> seg(2L * q);
        auto put = [&](long l, long r, Edge e) {
            for (l += q, r += q; l < r; l /= 2, r /= 2) {
                if (l & 1) seg[l++].push_back(e);
                if (r & 1) seg[--r].push_back(e);
            }
        };
        for (auto [l, r, e] : closed_) put(l, r, e);
        for (auto [e, info] : active_) {
            if (e.first != e.second) put(info.start, q, e);
        }

        // 巻き戻しのため経路圧縮せず、併合に成功したときだけ子と元のサイズを記録する。
        std::vector<int> parent(n_, -1), ans(q);
        std::vector<std::pair<int, int>> history;
        auto leader = [&](int u) {
            while (parent[u] >= 0) u = parent[u];
            return u;
        };
        auto dfs = [&](auto&& self, long k) -> void {
            int t = int(history.size());
            for (auto [u, v] : seg[k]) {
                u = leader(u);
                v = leader(v);
                if (u == v) continue;
                if (parent[u] > parent[v]) std::swap(u, v);
                history.emplace_back(v, parent[v]);
                parent[u] += parent[v];
                parent[v] = u;
            }
            if (k < q) {
                self(self, 2 * k);
                self(self, 2 * k + 1);
            } else {
                int i = int(k - q);
                auto [u, v] = queries_[i];
                if (u == -1) ans[i] = n_ - int(history.size());
                else if (v == -1) ans[i] = -parent[leader(u)];
                else ans[i] = leader(u) == leader(v);
            }
            while (int(history.size()) > t) {
                auto [v, old] = history.back();
                history.pop_back();
                parent[parent[v]] -= old;
                parent[v] = old;
            }
        };
        dfs(dfs, 1);
        return ans;
    }

    // 現在残っている辺とその本数。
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
    std::vector<std::pair<int, int>> queries_;

    Edge edge(int u, int v) const {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        if (u > v) std::swap(u, v);
        return {u, v};
    }

    int append(int u, int v) {
        int id = int(queries_.size());
        queries_.emplace_back(u, v);
        return id;
    }
};
