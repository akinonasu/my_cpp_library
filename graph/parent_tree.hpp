#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// 親配列から静的な根付き森（空も可）、または非空の無向木の隣接リストから根付き木を構築する。
// 頂点番号は [0, n)、歩数 k は非負。無向辺は両端に 1 回ずつ記録する。既定の根は 0。
// 根は -1（self_is_root が真なら自分自身も可）。各頂点から親をたどると根に着くこと。
// 構築時間・空間 O(n)。lca, dist, kth_ancestor, jump, path_segments は O(log(n+1))。
// root_path_sums は O(n)、path は経路の頂点数を p として O(p+1)。
// diameter, centroids は対象の木の頂点数を m として O(m)。
// その他の問い合わせは O(1)。異なる木の 2 頂点では is_ancestor は偽、lca, dist, jump は -1、
// path, path_segments は空を返す。dump は LOCAL 時のみ親配列を O(n) で出力する。
struct Tree {
    struct PathSegment {
        int l;     // 半開区間 [l, r) の左端 (0 <= l < r <= n)
        int r;     // 半開区間 [l, r) の右端
        bool rev;  // true なら r-1 から l の向き（u->LCA の上り方向）
    };

    Tree() = default;

    // Tree({-1}) などの親配列との曖昧さを避け、型が確定した隣接リストだけを受け取る。
    template <class G>
        requires std::is_same_v<G, std::vector<std::vector<int>>>
    explicit Tree(const G& g, int root = 0) : Tree(from_graph(g, root)) {}

    explicit Tree(const std::vector<int>& parent, bool self_is_root = true)
        : n_(int(parent.size())), par_(parent), children_(n_), dep_(n_), sz_(n_, 1),
          root_(n_), head_(n_), tin_(n_), inv_(n_) {
        for (int v = 0; v < n_; ++v) {
            if (self_is_root && par_[v] == v) par_[v] = -1;
            if (par_[v] == -1) {
                roots_.push_back(v);
                root_[v] = head_[v] = v;
            } else {
                assert(0 <= par_[v] && par_[v] < n_);
                children_[par_[v]].push_back(v);
            }
        }

        // 親から子へ深さと根を伝える。
        std::vector<int> order = roots_;
        order.reserve(n_);
        for (int i = 0; i < int(order.size()); ++i) {
            int v = order[i];
            for (int c : children_[v]) {
                root_[c] = root_[v];
                dep_[c] = dep_[v] + 1;
                order.push_back(c);
            }
        }
        assert(int(order.size()) == n_);

        // 子から親へ部分木サイズを集計し、最大の部分木を持つ子を先頭に置く。
        for (int i = n_ - 1; i >= 0; --i) {
            int v = order[i];
            for (int& c : children_[v]) {
                sz_[v] += sz_[c];
                if (sz_[c] > sz_[children_[v][0]]) std::swap(c, children_[v][0]);
            }
        }

        // 先頭の子を優先する非再帰 DFS で重軽分解する。部分木は [tin, tin + sz)。
        order.assign(roots_.rbegin(), roots_.rend());
        int timer = 0;
        while (!order.empty()) {
            int v = order.back();
            order.pop_back();
            tin_[v] = timer;
            inv_[timer++] = v;
            for (int i = int(children_[v].size()) - 1; i >= 0; --i) {
                int c = children_[v][i];
                head_[c] = i == 0 ? head_[v] : c;
                order.push_back(c);
            }
        }
    }

    // 非空の重みなし無向木（各辺を両方向に 1 回ずつ格納）を root で根付ける。時間・追加空間 O(n)。
    static Tree from_graph(const std::vector<std::vector<int>>& g, int root = 0) {
        int n = int(g.size());
#ifdef LOCAL
        assert(0 <= root && root < n);
#endif
        std::vector<int> parent(n, -1), order{root};
        order.reserve(n);
        for (int i = 0; i < int(order.size()); ++i) {
            int v = order[i];
#ifdef LOCAL
            assert(v == root || std::count(g[v].begin(), g[v].end(), parent[v]) == 1);
#endif
            for (int to : g[v]) {
#ifdef LOCAL
                assert(0 <= to && to < n);
                assert(to == parent[v] || (to != root && parent[to] == -1));
#endif
                if (to == parent[v]) continue;
                parent[to] = v;
                order.push_back(to);
            }
        }
#ifdef LOCAL
        assert(int(order.size()) == n);
#endif
        return Tree(parent);
    }

    int size() const { return n_; }
    const std::vector<int>& roots() const { return roots_; }

    int root(int v) const {
        assert(0 <= v && v < n_);
        return root_[v];
    }

    // 根の親は入力形式にかかわらず -1。
    int parent(int v) const {
        assert(0 <= v && v < n_);
        return par_[v];
    }

    // 木の辺 {u, v} を表す子側の頂点。辺の値を部分木や経路の集計に使うときに便利。
    int edge_to_child(int u, int v) const {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        assert(par_[u] == v || par_[v] == u);
        return par_[u] == v ? u : v;
    }

    // 子がいれば、先頭は部分木サイズが最大の子。
    const std::vector<int>& children(int v) const {
        assert(0 <= v && v < n_);
        return children_[v];
    }

    int depth(int v) const {
        assert(0 <= v && v < n_);
        return dep_[v];
    }

    int subtree_size(int v) const {
        assert(0 <= v && v < n_);
        return sz_[v];
    }

    // 各頂点について、属する木の根から自分まで（両端含む）の頂点値の和を元の頂点番号順で返す。
    // values.size() == size()、T の += は結合的・可換で途中の和が T に収まること。空の森も可。
    // 時間 O(n)、受け取った配列以外の追加空間 O(1)。
    template <class T>
    std::vector<T> root_path_sums(std::vector<T> values) const {
        assert(values.size() == par_.size());
        for (int v : inv_) {
            int p = par_[v];
            if (p != -1) values[v] += values[p];
        }
        return values;
    }

    // u が v の祖先か (u == v も true)
    bool is_ancestor(int u, int v) const {
        return tin(u) <= tin(v) && tin(v) < tout(u);
    }

    // 最小共通祖先 (別の木なら -1)
    int lca(int u, int v) const {
        assert(0 <= u && u < n_);
        assert(0 <= v && v < n_);
        if (root_[u] != root_[v]) return -1;
        while (head_[u] != head_[v]) {
            if (dep_[head_[u]] < dep_[head_[v]]) std::swap(u, v);
            u = par_[head_[u]];
        }
        return dep_[u] < dep_[v] ? u : v;
    }

    // 2頂点間の距離 (別の木なら -1)
    int dist(int u, int v) const {
        int w = lca(u, v);
        if (w == -1) return -1;
        return (dep_[u] - dep_[w]) + (dep_[v] - dep_[w]);
    }

    // v から k 個親を辿った祖先 (k == 0 なら v, 存在しなければ -1)
    int kth_ancestor(int v, int k) const {
        assert(0 <= v && v < n_);
        assert(k >= 0);
        if (k > dep_[v]) return -1;
        int target_dep = dep_[v] - k;
        while (dep_[head_[v]] > target_dep) {
            v = par_[head_[v]];
        }
        return inv_[tin_[v] - (dep_[v] - target_dep)];
    }

    // u から v へ k 歩進んだ頂点 (到達不可・別の木なら -1)
    int jump(int u, int v, int k) const {
        assert(k >= 0);
        int w = lca(u, v);
        if (w == -1) return -1;
        int d1 = dep_[u] - dep_[w];
        int d2 = dep_[v] - dep_[w];
        if (k > d1 + d2) return -1;
        if (k <= d1) return kth_ancestor(u, k);
        return kth_ancestor(v, d1 + d2 - k);
    }

    // u から v への最短パス上の頂点リスト (別の木なら空)
    std::vector<int> path(int u, int v) const {
        int w = lca(u, v);
        if (w == -1) return {};
        int up = dep_[u] - dep_[w];
        int len = up + (dep_[v] - dep_[w]);
        std::vector<int> res(len + 1);
        for (int i = 0; u != w; u = par_[u]) res[i++] = u;
        res[up] = w;
        for (int i = len; v != w; v = par_[v]) res[i--] = v;
        return res;
    }

    // DFS の訪問順。部分木は [tin(v), tout(v)) に対応する。
    int tin(int v) const {
        assert(0 <= v && v < n_);
        return tin_[v];
    }

    int tout(int v) const {
        assert(0 <= v && v < n_);
        return tin_[v] + sz_[v];
    }

    int vertex_at(int t) const {
        assert(0 <= t && t < n_);
        return inv_[t];
    }

    // 部分木 v に対応する半開区間 [l, r)
    std::pair<int, int> subtree_range(int v) const {
        return {tin(v), tout(v)};
    }

    // u から v へ進む順に区間を返す。rev が真の区間は逆順に読む。
    // edge が真なら各辺を子側の頂点で表し、LCA を除く（この場合 u == v なら空）。
    std::vector<PathSegment> path_segments(int u, int v, bool edge = false) const {
        assert(0 <= u && u < n_);
        assert(0 <= v && v < n_);
        if (root_[u] != root_[v]) return {};

        std::vector<PathSegment> up, down;
        while (head_[u] != head_[v]) {
            if (dep_[head_[u]] > dep_[head_[v]]) {
                up.push_back({tin_[head_[u]], tin_[u] + 1, true});
                u = par_[head_[u]];
            } else {
                down.push_back({tin_[head_[v]], tin_[v] + 1, false});
                v = par_[head_[v]];
            }
        }
        bool rev = dep_[u] > dep_[v];
        if (rev) std::swap(u, v);
        int l = tin_[u] + (edge ? 1 : 0);
        int r = tin_[v] + 1;
        if (l < r) up.push_back({l, r, rev});
        up.insert(up.end(), down.rbegin(), down.rend());
        return up;
    }

    // v が属する木の直径: {直径の長さ, 端点1, 端点2}
    std::tuple<int, int, int> diameter(int v = 0) const {
        assert(0 <= v && v < n_);
        auto farthest = [&](int start) -> std::pair<int, int> {
            std::vector<std::tuple<int, int, int>> st;
            st.emplace_back(start, -1, 0);
            int best_d = -1, best_v = start;
            while (!st.empty()) {
                auto [cur, prev, d] = st.back();
                st.pop_back();
                if (d > best_d) {
                    best_d = d;
                    best_v = cur;
                }
                if (par_[cur] != -1 && par_[cur] != prev) {
                    st.emplace_back(par_[cur], cur, d + 1);
                }
                for (int c : children_[cur]) {
                    if (c != prev) {
                        st.emplace_back(c, cur, d + 1);
                    }
                }
            }
            return {best_d, best_v};
        };

        auto [_, u] = farthest(v);
        auto [len, w] = farthest(u);
        return {len, u, w};
    }

    // v が属する木の重心 (1個または2個)
    std::vector<int> centroids(int v = 0) const {
        assert(0 <= v && v < n_);
        int c = root_[v];
        int total = sz_[c];
        while (!children_[c].empty()) {
            int child = children_[c][0];
            int rest = total - sz_[child];
            if (sz_[child] < rest) break;
            if (sz_[child] == rest) return {c, child};
            c = child;
        }
        return {c};
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int v = 0; v < n_; ++v) {
            if (v > 0) std::cerr << ' ';
            std::cerr << par_[v];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int n_ = 0;
    std::vector<int> roots_;
    std::vector<int> par_;
    std::vector<std::vector<int>> children_;
    std::vector<int> dep_;
    std::vector<int> sz_;
    std::vector<int> root_;
    std::vector<int> head_;
    std::vector<int> tin_;
    std::vector<int> inv_;
};
