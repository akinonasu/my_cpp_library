#pragma once
#include <bit>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Static Top Tree。空でない無向木 g の根を固定し、頂点値の変更後も木 DP を保つ。
// DP::Point は子の寄与、DP::Path は重い子の寄与を受け取る関数（ともにデフォルト構築可能）。
//   e(), rake(a,b) : 隣接リスト順で子の寄与をまとめる単位元・結合演算。可換性は不要。
//   vertex(x,l,r,leaf) : 頂点値 x と、重い子の前後の集約 l,r から Path を作る。
//     葉なら leaf=true、l=r=e()。このときは重い子を必要としない定数関数を作る。
//   compress(upper,lower) : 上側の関数に下側の結果を渡す合成 upper ∘ lower。
//   finish(path) : 葉まで合成した Path から部分木の答え (Point) を取り出す。
// 各演算と値のコピーが O(1) のとき、構築時間・空間 O(n)、set・subtree_prod は
// 最悪 O(log(n+1))、get・all_prod は O(1)。1 <= n <= 2^30。
template <class T, class DP>
struct StaticTopTree {
    using Point = typename DP::Point;
    using Path = typename DP::Path;

    StaticTopTree(const std::vector<std::vector<int>>& g, const std::vector<T>& values, int root = 0) : values_(values) {
        int n = int(g.size());
        assert(0 <= root && root < n && n <= (1 << 30) && int(values.size()) == n);
        nodes_.reserve(2L * n - 1);
        nodes_.resize(n);
        std::vector<int> order{root}, parent(n, -1), size(n, 1), heavy(n, -1), top(n);
        for (int i = 0; i < n; ++i) {
            int v = order[i];
            for (int u : g[v]) {
                if (u == parent[v]) continue;
                parent[u] = v;
                order.push_back(u);
            }
        }
        for (int i = n - 1; i > 0; --i) {
            int v = order[i], p = parent[v];
            size[p] += size[v];
            if (heavy[p] == -1 || size[v] > size[heavy[p]]) heavy[p] = v;
        }

        // 各パスの先頭を下から処理。軽い子の部分木は既に 1 個の節点にまとまっている。
        std::vector<std::pair<int, int>> path, left, right;
        for (int i = n - 1; i >= 0; --i) {
            int h = order[i];
            if (h != root && heavy[parent[h]] == h) continue;
            path.clear();
            for (int v = h; v != -1; v = heavy[v]) {
                left.clear();
                right.clear();
                bool after = false;
                for (int u : g[v]) {
                    if (u == parent[v]) continue;
                    if (u == heavy[v]) {
                        after = true;
                        continue;
                    }
                    (after ? right : left).emplace_back(top[u], size[u]);
                }
                int l = fold(left, Kind::Rake), r = fold(right, Kind::Rake);
                attach(v, heavy[v] == -1 ? Kind::Leaf : Kind::Vertex, l, r);
                int weight = size[v] - (heavy[v] == -1 ? 0 : size[heavy[v]]);
                path.emplace_back(v, weight);
            }
            top[h] = fold(path, Kind::Compress);
        }
        root_ = top[root];
    }

    T get(int v) const {
        assert(0 <= v && v < int(values_.size()));
        return values_[v];
    }

    void set(int v, const T& x) {
        assert(0 <= v && v < int(values_.size()));
        values_[v] = x;
        for (int i = v; i != -1; i = nodes_[i].parent) pull(i);
    }

    Point all_prod() const { return DP::finish(nodes_[root_].path); }

    // v から下のパスだけを取り出す。左側から上ったときだけ、続く右部分が必要。
    Point subtree_prod(int v) const {
        assert(0 <= v && v < int(values_.size()));
        Path path = nodes_[v].path;
        while (nodes_[v].parent != -1) {
            int p = nodes_[v].parent;
            if (nodes_[p].kind != Kind::Compress) break;
            if (nodes_[p].left == v) path = DP::compress(path, nodes_[nodes_[p].right].path);
            v = p;
        }
        return DP::finish(path);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(values_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    enum class Kind { Leaf, Vertex, Rake, Compress };
    struct Node {
        Kind kind = Kind::Leaf;
        int parent = -1, left = -1, right = -1;
        Path path{};
        Point point{};
    };
    int root_;
    std::vector<T> values_;
    std::vector<Node> nodes_;

    Point point(int i) const {
        if (i == -1) return DP::e();
        const auto& t = nodes_[i];
        return t.kind == Kind::Rake ? t.point : DP::finish(t.path);
    }

    void pull(int i) {
        auto& t = nodes_[i];
        if (t.kind == Kind::Rake) {
            t.point = DP::rake(point(t.left), point(t.right));
        } else if (t.kind == Kind::Compress) {
            t.path = DP::compress(nodes_[t.left].path, nodes_[t.right].path);
        } else {
            t.path = DP::vertex(values_[i], point(t.left), point(t.right), t.kind == Kind::Leaf);
        }
    }

    void attach(int i, Kind kind, int l, int r) {
        nodes_[i].kind = kind;
        nodes_[i].left = l;
        nodes_[i].right = r;
        if (l != -1) nodes_[l].parent = i;
        if (r != -1) nodes_[r].parent = i;
        pull(i);
    }

    // 重みを幅とする区間の中心を 2 倍し、上位ビットの共通なものから併合する。
    // 総重み W の列で重み w の項から隣の中心までは w 以上。合流のビット位置は
    // 単調に上がり深さ O(1+log(W/w))。軽い辺を越えるたび部分木サイズは半分以下で、
    // 各段の重み比の積は n 以下なので、全体でも深さ O(log(n+1))。
    int fold(const std::vector<std::pair<int, int>>& items, Kind kind) {
        if (items.empty()) return -1;
        if (items.size() == 1) return items[0].first;
        std::vector<std::pair<int, int>> stack;
        auto join = [&]() {
            int r = stack.back().first;
            stack.pop_back();
            int l = stack.back().first, id = int(nodes_.size());
            nodes_.emplace_back();
            attach(id, kind, l, r);
            stack.back().first = id;
        };
        unsigned int offset = 0, prev = 0;
        for (auto [id, w] : items) {
            unsigned int center = offset + w;
            int level = std::bit_width(prev ^ center);
            while (stack.size() >= 2 && stack.back().second < level) join();
            stack.emplace_back(id, level);
            prev = center;
            offset += 2U * w;
        }
        while (stack.size() >= 2) join();
        return stack[0].first;
    }
};
