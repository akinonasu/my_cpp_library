#pragma once
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
#include "unionfind.hpp"

// 併合の途中で、指定した頂点が属する連結成分だけを列挙できる Union-Find。
// 頂点は [0,n)。構築・空間 O(n)、併合・代表・連結判定・サイズ取得は償却 O(α(n))。
struct EnumerableUnionFind {
    EnumerableUnionFind() = default;
    explicit EnumerableUnionFind(int n) : uf_(n), next_(n) {
        std::iota(next_.begin(), next_.end(), 0);
    }

    int leader(int v) { return uf_.leader(v); }
    bool same(int u, int v) { return uf_.same(u, v); }
    int size(int v) { return uf_.size(v); }
    int count() const { return uf_.count(); }

    bool merge(int u, int v) {
        if (!uf_.merge(u, v)) return false;
        // 異なる成分の環を、u と v の次の頂点を入れ替えて一つにつなぐ。
        std::swap(next_[u], next_[v]);
        return true;
    }

    // v を含む成分の全頂点を順不同で返す。返した配列は後の併合で変わらない。
    // 成分サイズ k に対して時間・返却領域 O(k)。
    std::vector<int> members(int v) const {
        assert(0 <= v && v < int(next_.size()));
        std::vector<int> result;
        int u = v;
        do {
            result.push_back(u);
            u = next_[u];
        } while (u != v);
        return result;
    }

    void dump() const {
#ifdef LOCAL
        uf_.dump();
#endif
    }

   private:
    UnionFind uf_;
    std::vector<int> next_;
};
