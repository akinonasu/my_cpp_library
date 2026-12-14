#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 無向グラフの形状を判定する。頂点は [0, n)、自己ループ・多重辺も扱える。
// 隣接リストは各辺を両端に 1 回ずつ（自己ループは同じ頂点に 2 回）記録する。
// 頂点数からの構築 O(n)、隣接リストからの構築 O(n + m)（コピー）、辺追加は償却 O(1)。
// 構築・辺追加後、最初の形状判定または build() で O(n + m) の集計を行う。
// 次の辺追加までは各判定 O(1)。頂点数・辺数の取得は常に O(1)。空間 O(n + m)。
// 空グラフは連結・森・完全・正則・オイラーとし、木・パス・閉路・スター・なもりとはしない。
struct UndirectedGraphClassifier {
    explicit UndirectedGraphClassifier(int n) {
        assert(n >= 0);
        adj_.resize(n);
    }

    explicit UndirectedGraphClassifier(const std::vector<std::vector<int>>& g) : adj_(g) {
        long degree_sum = 0;
        for (const auto& neighbors : g) degree_sum += long(neighbors.size());
        m_ = int(degree_sum / 2);
    }

    void add_edge(int u, int v) {
        assert(0 <= u && u < vertex_count() && 0 <= v && v < vertex_count());
        adj_[u].push_back(v);
        adj_[v].push_back(u);
        ++m_;
        summary_.components = -1;
    }

    // 判定前に集計を済ませたいときに呼ぶ。
    void build() { summary(); }

    int vertex_count() const { return int(adj_.size()); }
    int edge_count() const { return m_; }

    int count_connected_components() const { return summary().components; }
    bool is_simple() const { return summary().simple; }
    bool is_connected() const { return count_connected_components() <= 1; }
    bool is_bipartite() const { return summary().bipartite; }

    // 無向グラフが森なら m = n - 連結成分数。逆も自己ループ・多重辺を含めて成り立つ。
    bool is_forest() const { return m_ == vertex_count() - count_connected_components(); }
    bool is_tree() const { return m_ == vertex_count() - 1 && is_connected(); }
    bool is_path() const { return is_tree() && summary().max_degree <= 2; }
    bool is_star() const { return is_tree() && summary().max_degree == vertex_count() - 1; }

    // 単純な閉路（3 頂点以上）。
    bool is_cycle() const {
        return vertex_count() >= 3 && is_connected() && is_regular(2);
    }

    bool is_complete() const {
        int n = vertex_count();
        return m_ == long(n) * (n - 1) / 2 && is_simple();
    }

    // なもりは閉路をちょうど 1 つ持つ連結な単純グラフ。
    bool is_namori() const {
        return vertex_count() > 0 && m_ == vertex_count() && is_simple() && is_connected();
    }

    // k を省略すると全頂点の次数が等しいかを判定する。
    bool is_regular(int k = -1) const {
        if (vertex_count() == 0) return true;
        const auto& s = summary();
        return s.min_degree == s.max_degree && (k == -1 || s.min_degree == k);
    }

    // 孤立点を無視してオイラー閉路を持つか。辺がなければ真。
    bool is_eulerian() const { return summary().eulerian; }

    void dump() const {
#ifdef LOCAL
        for (int u = 0; u < vertex_count(); ++u) {
            std::cerr << u << ": [";
            for (int i = 0; i < int(adj_[u].size()); ++i) {
                if (i > 0) std::cerr << ' ';
                std::cerr << adj_[u][i];
            }
            std::cerr << "]\n";
        }
#endif
    }

private:
    struct Summary {
        int components = -1;  // 未集計
        int min_degree = 0, max_degree = 0;
        bool simple = true, bipartite = true, eulerian = true;
    };
    std::vector<std::vector<int>> adj_;
    int m_ = 0;
    mutable Summary summary_;

    const Summary& summary() const {
        if (summary_.components >= 0) return summary_;
        int n = vertex_count();
        Summary s;
        s.components = 0;
        if (n > 0) s.min_degree = int(adj_[0].size());
        int nonempty_components = 0;
        std::vector<int> color(n, -1), seen_from(n, -1), stack;
        for (int root = 0; root < n; ++root) {
            if (color[root] != -1) continue;
            ++s.components;
            if (!adj_[root].empty()) ++nonempty_components;
            color[root] = 0;
            stack.push_back(root);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                int degree = int(adj_[u].size());
                s.min_degree = std::min(s.min_degree, degree);
                s.max_degree = std::max(s.max_degree, degree);
                if (degree % 2 != 0) s.eulerian = false;
                for (int v : adj_[u]) {
                    assert(0 <= v && v < n);
                    if (v == u || seen_from[v] == u) s.simple = false;
                    seen_from[v] = u;
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        stack.push_back(v);
                    } else if (color[v] == color[u]) {
                        s.bipartite = false;
                    }
                }
            }
        }
        if (nonempty_components > 1) s.eulerian = false;
        summary_ = s;
        return summary_;
    }
};
