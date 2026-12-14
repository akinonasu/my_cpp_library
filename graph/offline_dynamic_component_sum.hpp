#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

// 無向多重グラフの辺追加・削除、頂点への加算、連結成分の総和を登録して一括処理する。
// 頂点は [0,n)。初期値と加算値は負でもよい。自己ループ可。個数はすべて int の範囲。
// 初期辺を含む辺追加 m 回、頂点加算 a 回、問い合わせ q 回。保持空間 O(n+m+a+q)。
// 構築 O(n)、初期辺付きは O(n + m log(m+2))。辺の更新は償却 O(log(m+2))、他の登録は償却 O(1)。
// solve は時間 O(n + (m log(q+2) + a + q) log(n+2))、追加空間 O(n + m log(q+2) + q)。
struct OfflineDynamicComponentSum {
    explicit OfflineDynamicComponentSum(const std::vector<long>& weights)
        : n_(int(weights.size())), initial_(weights) {}

    // 各辺を両端に 1 回ずつ記録する。自己ループは同じ行に 2 回。
    OfflineDynamicComponentSum(const std::vector<std::vector<int>>& g, const std::vector<long>& weights)
        : OfflineDynamicComponentSum(weights) {
        assert(int(g.size()) == n_);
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
            if (u != v && l < r) closed_.push_back({l, r, it->first});
            active_.erase(it);
        }
        return true;
    }

    void add_weight(int v, long x) {
        assert(0 <= v && v < n_);
        updates_.push_back({int(queries_.size()), v, x});
    }

    // v を含む連結成分の総和を問い合わせ、回答の添字を返す。
    int query_sum(int v) {
        assert(0 <= v && v < n_);
        int id = int(queries_.size());
        queries_.push_back(v);
        return id;
    }

    // 回答は登録順。問い合わせがなければ空。操作を追加して再実行してもよい。
    std::vector<__int128_t> solve() const {
        int q = int(queries_.size());
        if (!q) return {};

        // 問い合わせを時刻とする。葉を必ず時刻順に訪れるように葉数は 2 冪にする。
        long base = std::bit_ceil(unsigned(q));
        std::vector<std::vector<Edge>> seg(2 * base);
        auto put = [&](long l, long r, Edge e) {
            for (l += base, r += base; l < r; l /= 2, r /= 2) {
                if (l & 1) seg[l++].push_back(e);
                if (r & 1) seg[--r].push_back(e);
            }
        };
        for (auto [l, r, e] : closed_) put(l, r, e);
        for (auto [e, info] : active_) {
            if (e.first != e.second) put(info.start, q, e);
        }

        // sum[v] は経路圧縮しない Union-Find の部分木和。加算は根までの全祖先に反映する。
        std::vector<__int128_t> sum(initial_.begin(), initial_.end()), ans(q);
        std::vector<int> parent(n_, -1);
        std::vector<std::pair<int, int>> history;
        auto leader = [&](int v) {
            while (parent[v] >= 0) v = parent[v];
            return v;
        };
        int next = 0;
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
                sum[u] += sum[v];
            }
            if (k < base) {
                self(self, 2 * k);
                self(self, 2 * k + 1);
            } else if (k < base + q) {
                int i = int(k - base);
                while (next < int(updates_.size()) && updates_[next].time == i) {
                    auto& add = updates_[next++];
                    for (int v = add.v; v >= 0; v = parent[v]) sum[v] += add.x;
                }
                ans[i] = sum[leader(queries_[i])];
            }
            // 併合だけを戻す。子の「現在の」部分木和を引くので、加算は分割後も残る。
            while (int(history.size()) > t) {
                auto [v, old] = history.back();
                history.pop_back();
                int u = parent[v];
                sum[u] -= sum[v];
                parent[u] -= old;
                parent[v] = old;
            }
        };
        dfs(dfs, 1);
        return ans;
    }

    // 初期値、登録済みの加算と現在残っている辺の本数。
    void dump() const {
#ifdef LOCAL
        for (int v = 0; v < n_; ++v) std::cerr << "a[" << v << "] = " << initial_[v] << '\n';
        for (auto& add : updates_) std::cerr << "a[" << add.v << "] += " << add.x << '\n';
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
    struct Update {
        int time, v;
        long x;
    };
    int n_;
    std::vector<long> initial_;
    std::map<Edge, Active> active_;
    std::vector<Interval> closed_;
    std::vector<Update> updates_;
    std::vector<int> queries_;

    Edge edge(int u, int v) const {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        if (u > v) std::swap(u, v);
        return {u, v};
    }
};
