#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>
#include "unionfind.hpp"

// Union-Find の併合履歴を二分木の森にする。元の頂点 [0,n) が葉。0 <= n, 2n-1 は int に収まること。
// 併合に成功するたびに n から順に親を追加する。重み順に併合すれば Kruskal の再構築木になる。
// 構築・空間 O(n)。merge, root は償却 O(α(n))、roots は O(n)、他の取得は O(1)。
struct MergeHistoryTree {
    explicit MergeHistoryTree(int n) : uf_(n), top_(n), parent_(n, -1), nodes_(n) {
        assert(0 <= n && 2L * n - 1 <= std::numeric_limits<int>::max());
        std::iota(top_.begin(), top_.end(), 0);
    }

    // 元の頂点 a, b の属する成分を併合し、新しい履歴頂点の番号を返す。同じ成分なら何もせず -1。
    int merge(int a, int b, long weight = 0) {
        int x = root(a), y = root(b);
        if (x == y) return -1;
        int v = node_count();
        nodes_.push_back({{x, y}, size(x) + size(y), weight});
        parent_.push_back(-1);
        parent_[x] = parent_[y] = v;
        uf_.merge(a, b);
        top_[uf_.leader(a)] = v;
        return v;
    }

    // 元の頂点 a が属する成分の現在の履歴頂点。
    int root(int a) { return top_[uf_.leader(a)]; }
    int node_count() const { return int(nodes_.size()); }

    std::vector<int> roots() const {
        std::vector<int> res;
        for (int v = 0; v < node_count(); ++v) {
            if (parent_[v] == -1) res.push_back(v);
        }
        return res;
    }

    // 以下の v は葉を含む履歴頂点。根の親は -1。parents() はその時点の森の親配列。
    const std::vector<int>& parents() const { return parent_; }
    int parent(int v) const {
        assert(0 <= v && v < node_count());
        return parent_[v];
    }

    // 子は merge の引数順。葉なら {-1,-1}。size はその頂点の下の葉数、weight は併合時の値（葉は 0）。
    std::array<int, 2> children(int v) const { return node(v).children; }
    int size(int v) const { return node(v).size; }
    long weight(int v) const { return node(v).weight; }

    void dump() const {
#ifdef LOCAL
        uf_.dump();
        for (int v = int(top_.size()); v < node_count(); ++v) {
            auto [x, y] = children(v);
            std::cerr << v << ": " << x << ' ' << y << " (" << weight(v) << ")\n";
        }
#endif
    }

   private:
    struct Node {
        std::array<int, 2> children{-1, -1};
        int size = 1;
        long weight = 0;
    };

    UnionFind uf_;
    std::vector<int> top_, parent_;
    std::vector<Node> nodes_;

    const Node& node(int v) const {
        assert(0 <= v && v < node_count());
        return nodes_[v];
    }
};
