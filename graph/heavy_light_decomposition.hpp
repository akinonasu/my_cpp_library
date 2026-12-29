#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// 無向木を重軽分解し、パスを O(log n) 個、部分木を 1 個の半開区間で表す。
// 非空の無向連結木（頂点は [0, n)、各辺を両方向に 1 回ずつ格納）が前提。
// 隣接リストからは構築直後に問い合わせ可（既定の根は 0）。頂点数からは全辺追加後に build(root) を呼ぶ。
// 構築は非再帰で時間・空間 O(n)、LCA・祖先・パス分解は O(log n)。
class HeavyLightDecomposition {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> parent_, depth_, sz_, heavy_, head_, in_, out_, rev_;

#ifdef LOCAL
    bool built_ = false;
#endif
    void assert_built() const {
#ifdef LOCAL
        assert(built_ && "HeavyLightDecomposition: call build() before querying");
#endif
    }

    HeavyLightDecomposition(int n, std::vector<std::vector<int>> graph)
        : n(n), g(std::move(graph)), parent_(n, -1), depth_(n, 0), sz_(n, 0), heavy_(n, -1), head_(n, 0), in_(n, 0), out_(n, 0), rev_(n, 0) {}

   public:
    explicit HeavyLightDecomposition(int n)
        : HeavyLightDecomposition(n, std::vector<std::vector<int>>(n)) {}

    explicit HeavyLightDecomposition(const std::vector<std::vector<int>>& g, int root = 0)
        : HeavyLightDecomposition(from_graph(g, root)) {}

    explicit HeavyLightDecomposition(std::vector<std::vector<int>>&& g, int root = 0)
        : HeavyLightDecomposition(from_graph(std::move(g), root)) {}

    // 隣接リストの順序を保って構築する。直後から問い合わせ可能で、build(root) による再根付けも可。
    static HeavyLightDecomposition from_graph(std::vector<std::vector<int>> g, int root = 0) {
        int n = int(g.size());
        HeavyLightDecomposition hld(n, std::move(g));
        hld.build(root);
        return hld;
    }

    // 無向辺を追加
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        g[u].push_back(v);
        g[v].push_back(u);
#ifdef LOCAL
        built_ = false;
#endif
    }

    // 根を変えて再構築すると、各頂点のインデックスも変わり得る。
    void build(int root = 0) {
        assert(0 <= root && root < n);

        // 逆引き配列を一時的に使い、親が子より先に来る順序を作る。
        auto& order = rev_;
        order[0] = root;
        parent_[root] = -1;
        depth_[root] = 0;
        int count = 1;
        for (int i = 0; i < count; ++i) {
            int u = order[i];
            for (int v : g[u]) {
                if (v == parent_[u]) continue;
                parent_[v] = u;
                depth_[v] = depth_[u] + 1;
                assert(count < n);
                order[count++] = v;
            }
        }
        assert(count == n);

        // 部分木サイズが最大の子を選ぶ。同率なら隣接リストの先頭を優先する。
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            sz_[u] = 1;
            heavy_[u] = -1;
            for (int v : g[u]) {
                if (v == parent_[u]) continue;
                sz_[u] += sz_[v];
                if (heavy_[u] == -1 || sz_[v] > sz_[heavy_[u]]) heavy_[u] = v;
            }
        }

        // 部分木の区間を、頂点自身、重い子、残りの子（隣接順）の順に割り当てる。
        in_[root] = 0;
        head_[root] = root;
        for (int u : order) {
            out_[u] = in_[u] + sz_[u];
            int pos = in_[u] + 1;
            int h = heavy_[u];
            if (h != -1) {
                head_[h] = head_[u];
                in_[h] = pos;
                pos += sz_[h];
            }
            for (int v : g[u]) {
                if (v == parent_[u] || v == h) continue;
                head_[v] = v;
                in_[v] = pos;
                pos += sz_[v];
            }
        }
        for (int u = 0; u < n; ++u) rev_[in_[u]] = u;
#ifdef LOCAL
        built_ = true;
#endif
    }

    // -------------------------------------------------------------
    // 各種情報へのアクセサ (ゲッター)
    // -------------------------------------------------------------

    // 頂点 u の親
    [[nodiscard]] int parent(int u) const {
        assert_built();
        return parent_[u];
    }

    // 頂点 u の深さ (根は 0)
    [[nodiscard]] int depth(int u) const {
        assert_built();
        return depth_[u];
    }

    // 部分木 u のサイズ
    [[nodiscard]] int subtree_size(int u) const {
        assert_built();
        return sz_[u];
    }

    // 頂点 u に対応する配列上のインデックス (get_pos と同じ)
    [[nodiscard]] int index(int u) const {
        assert_built();
        return in_[u];
    }
    [[nodiscard]] int get_pos(int u) const { return index(u); }

    // order()[index(v)] == v。O(1) で参照を返す。再構築すると順序も変わり得る。
    const std::vector<int>& order() const {
        assert_built();
        return rev_;
    }

    // 頂点番号順の値をセグ木などに渡す順に並べる。時間・空間 O(n)。
    template <class T>
    std::vector<T> reorder(const std::vector<T>& a) const {
        assert(int(a.size()) == n);
        std::vector<T> result;
        result.reserve(n);
        for (int v : order()) result.push_back(a[v]);
        return result;
    }

    // 部分木 u に対応する半開区間 [subtree_l, subtree_r)
    [[nodiscard]] int subtree_l(int u) const { return index(u); }
    [[nodiscard]] int subtree_r(int u) const {
        assert_built();
        return out_[u];
    }
    [[nodiscard]] std::pair<int, int> subtree_range(int u) const {
        assert_built();
        return {in_[u], out_[u]};
    }

    // 辺 (u, v) のうち、子側（根から遠い方）の頂点を返す
    [[nodiscard]] int edge_to_child(int u, int v) const {
        assert_built();
        return depth_[u] > depth_[v] ? u : v;
    }

    // -------------------------------------------------------------
    // 木の基本クエリ
    // -------------------------------------------------------------

    // LCA (最小共通祖先)
    [[nodiscard]] int lca(int u, int v) const {
        assert_built();
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] > depth_[head_[v]]) std::swap(u, v);
            v = parent_[head_[v]];
        }
        return depth_[u] < depth_[v] ? u : v;
    }

    // 頂点間の距離 (辺の数)
    [[nodiscard]] int dist(int u, int v) const {
        int w = lca(u, v);
        return depth_[u] + depth_[v] - 2 * depth_[w];
    }

    // 頂点 u から根方向に k 個さかのぼった祖先 (存在しない場合は -1)
    [[nodiscard]] int kth_ancestor(int u, int k) const {
        assert_built();
        if (k < 0 || depth_[u] < k) return -1;
        while (u != -1) {
            int d = depth_[u] - depth_[head_[u]];
            if (k <= d) return rev_[in_[u] - k];
            k -= d + 1;
            u = parent_[head_[u]];
        }
        return -1;
    }

    // 頂点 u から v への最短パス上で k 番目の頂点 (0-indexed: k=0 は u)
    [[nodiscard]] int jump(int u, int v, int k) const {
        int l = lca(u, v);
        int d1 = depth_[u] - depth_[l];
        int d2 = depth_[v] - depth_[l];
        if (k < 0 || k > d1 + d2) return -1;
        if (k <= d1) return kth_ancestor(u, k);
        return kth_ancestor(v, d1 + d2 - k);
    }

    // -------------------------------------------------------------
    // セグメント木連携用クエリ
    // -------------------------------------------------------------

    // 可換演算用パスクエリ
    // edge = false : 頂点クエリ
    // edge = true  : 辺クエリ (LCA が除外される)
    template <class F>
    void path_query(int u, int v, bool edge, F&& f) const {
        assert_built();
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] > depth_[head_[v]]) std::swap(u, v);
            f(in_[head_[v]], in_[v] + 1);
            v = parent_[head_[v]];
        }
        if (depth_[u] > depth_[v]) std::swap(u, v);
        int l = in_[u] + (edge ? 1 : 0);
        int r = in_[v] + 1;
        if (l < r) {
            f(l, r);
        }
    }

    // 非可換演算用パスクエリ (u -> v の向きを考慮)
    // f_up(l, r):   u -> lca 方向 (逆順・右から左に合成)
    // f_down(l, r): lca -> v 方向 (正順・左から右に合成)
    template <class F1, class F2>
    void path_non_commutative_query(int u, int v, bool edge, F1&& f_up, F2&& f_down) const {
        int l = lca(u, v);
        int curr_u = u;
        while (head_[curr_u] != head_[l]) {
            f_up(in_[head_[curr_u]], in_[curr_u] + 1);
            curr_u = parent_[head_[curr_u]];
        }
        if (curr_u != l) {
            f_up(in_[l] + 1, in_[curr_u] + 1);
        }
        if (!edge) {
            f_up(in_[l], in_[l] + 1);
        }

        std::vector<std::pair<int, int>> down_intervals;
        int curr_v = v;
        while (head_[curr_v] != head_[l]) {
            down_intervals.emplace_back(in_[head_[curr_v]], in_[curr_v] + 1);
            curr_v = parent_[head_[curr_v]];
        }
        if (curr_v != l) {
            down_intervals.emplace_back(in_[l] + 1, in_[curr_v] + 1);
        }
        for (auto it = down_intervals.rbegin(); it != down_intervals.rend(); ++it) {
            f_down(it->first, it->second);
        }
    }

    // 部分木クエリ
    // edge = false : 頂点クエリ
    // edge = true  : 辺クエリ (根 u に入る辺が除外される)
    template <class F>
    void subtree_query(int u, bool edge, F&& f) const {
        assert_built();
        int l = in_[u] + (edge ? 1 : 0);
        int r = out_[u];
        if (l < r) {
            f(l, r);
        }
    }

    void dump() const {
#ifdef LOCAL
        assert_built();
        std::cerr << '[';
        for (int v = 0; v < n; ++v) {
            if (v) std::cerr << ' ';
            std::cerr << parent_[v];
        }
        std::cerr << "]\n";
#endif
    }
};
