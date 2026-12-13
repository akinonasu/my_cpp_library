#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 完全永続 Union-Find。版 0 は n 個の孤立点。どの版からも分岐して併合できる。
// merge(v, a, b) は版 v を変更せず、既に連結でも新しい版番号を返す。
// 頂点数・版数・節点数は int に収まること。構築・versions・count は O(1)。
// leader・same・size は O(log²(n+2))、merge は償却 O(log²(n+2))。
// q 回の併合のうち実際に成分を結んだ回数を k として空間 O(1+q+k log(n+2))。
struct PersistentUnionFind {
    explicit PersistentUnionFind(int n = 0) : n_(n), versions_{{0, n}} { assert(n >= 0); }

    int versions() const { return int(versions_.size()); }

    int count(int v) const {
        assert(0 <= v && v < versions());
        return versions_[v].count;
    }

    int leader(int v, int a) const { return find(v, a).first; }
    bool same(int v, int a, int b) const { return leader(v, a) == leader(v, b); }
    int size(int v, int a) const { return find(v, a).second; }

    int merge(int v, int a, int b) {
        auto [x, sx] = find(v, a);
        auto [y, sy] = find(v, b);
        Version next = versions_[v];
        if (x != y) {
            if (sx < sy) std::swap(x, y);
            next.root = set(next.root, 0, n_, x, -(sx + sy));
            next.root = set(next.root, 0, n_, y, x);
            --next.count;
        }
        assert(versions() < std::numeric_limits<int>::max());
        versions_.push_back(next);
        return versions() - 1;
    }

    // 最後に作った版の連結成分を出力する。
    void dump() const {
#ifdef LOCAL
        std::vector<std::vector<int>> groups(n_);
        for (int i = 0; i < n_; ++i) groups[leader(versions() - 1, i)].push_back(i);
        for (const auto& g : groups) {
            if (g.empty()) continue;
            std::cerr << '[';
            for (int i = 0; i < int(g.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << g[i];
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    struct Version {
        int root, count;
    };
    struct Node {
        int left, right;
    };
    int n_;
    std::vector<Version> versions_;
    std::vector<Node> nodes_{{0, 0}};

    // 永続配列の葉の left に親番号、根ならサイズの負値を格納。未作成なら -1。
    int get(int k, int p) const {
        int l = 0, r = n_;
        while (k && r - l > 1) {
            int m = l + (r - l) / 2;
            if (p < m) {
                k = nodes_[k].left;
                r = m;
            } else {
                k = nodes_[k].right;
                l = m;
            }
        }
        return k ? nodes_[k].left : -1;
    }

    int set(int k, int l, int r, int p, int x) {
        Node node = nodes_[k];
        if (r - l == 1) {
            node.left = x;
        } else {
            int m = l + (r - l) / 2;
            if (p < m)
                node.left = set(node.left, l, m, p, x);
            else
                node.right = set(node.right, m, r, p, x);
        }
        assert(nodes_.size() < std::numeric_limits<int>::max());
        nodes_.push_back(node);
        return int(nodes_.size()) - 1;
    }

    std::pair<int, int> find(int v, int a) const {
        assert(0 <= v && v < versions() && 0 <= a && a < n_);
        while (true) {
            int p = get(versions_[v].root, a);
            if (p < 0) return {a, -p};
            a = p;
        }
    }
};
