#pragma once
#include <cassert>
#include <queue>
#include <utility>
#include <vector>
#include "../data_structure/unionfind/unionfind.hpp"

// 親を子より先に並べ、Σ_{i<j} d[順序[i]] c[順序[j]] を最小化する。{最小値, 順序} を返す。
// parent は根だけ -1 の根付き木（空なら {0, {}}）。c, d は非負で、各総和と最小値は long に収まること。
// 時間 O(n log(n+1))、追加空間 O(n)。
inline std::pair<long, std::vector<int>> tree_minimum_inversions(const std::vector<int>& parent, const std::vector<long>& c, const std::vector<long>& d) {
    int n = int(parent.size());
    assert(parent.size() == c.size() && c.size() == d.size());
    if (!n) return {0, {}};
    struct Block {
        int first, last;
        long c, d;

        bool operator<(const Block& b) const {
            // d = 0 は (0, 0) も含めて比を +∞ とする。交差積だけでは (0, 0) の比較が推移的でない。
            if (d == 0 || b.d == 0) return d > b.d;
            return __int128_t(c) * b.d < __int128_t(b.c) * d;
        }
    };
    UnionFind uf(n);
    std::vector<Block> block(n);
    std::vector<int> next(n, -1);
    std::priority_queue<Block> que;
    for (int i = 0; i < n; ++i) {
        assert(-1 <= parent[i] && parent[i] < n && c[i] >= 0 && d[i] >= 0);
        block[i] = {i, i, c[i], d[i]};
        if (parent[i] != -1) que.push(block[i]);
    }

    long cost = 0;
    while (uf.count() > 1) {
        // 根以外で c/d 最大のブロックを親の直後まで前に動かす。
        // 間の各ブロックとは交換可能で、比の大小から費用は増えない。
        assert(!que.empty());
        Block b = que.top();
        que.pop();
        int u = uf.leader(b.first);
        if (block[u].first != b.first || block[u].last != b.last) continue;
        int v = uf.leader(parent[b.first]);
        Block a = block[v];
        cost += a.d * b.c;
        next[a.last] = b.first;
        uf.merge(v, u);
        Block& merged = block[uf.leader(v)];
        merged = {a.first, b.last, a.c + b.c, a.d + b.d};
        if (parent[a.first] != -1) que.push(merged);
    }
    std::vector<int> order;
    order.reserve(n);
    for (int i = block[uf.leader(0)].first; i != -1; i = next[i]) order.push_back(i);
    return {cost, std::move(order)};
}
