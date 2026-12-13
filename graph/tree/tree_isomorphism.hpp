#pragma once
#include <algorithm>
#include <cassert>
#include <map>
#include <utility>
#include <vector>

// 重みなし無向木・森の同型判定と部分木の分類。頂点は [0, n)、各辺を両方向に記録する。
// 隣接リストの順序は問わない。各関数は合計頂点数 n に対して時間 O(n log(n+1))、追加空間 O(n)。
// 同型なら {true, p}（g の頂点 v に h の頂点 p[v] が対応）、非同型なら {false, {}}。
// 空同士は {true, {}}。空の木では根の指定を無視する。
namespace internal {

// root == -1 なら森の各成分を中心で根付ける。頂点 n を全体の仮の根とする。
// 子の ID 列を共通の辞書で分類し、頂点の対応が必要なときだけ訪問順も記録する。
inline std::vector<int> tree_iso_encode(const std::vector<std::vector<int>>& g, int root,
                                        std::map<std::vector<int>, int>& dict, std::vector<int>* traversal = nullptr) {
    int n = int(g.size());
    std::vector<std::vector<int>> children(n + 1);
    std::vector<int> degree(n), layer(n, -1), order;
    order.reserve(n + 1);
    for (int v = 0; v < n; ++v) {
        // 根を指定した場合は仮の根への辺も数え、最後まで残す。
        degree[v] = int(g[v].size()) + (v == root);
        if (degree[v] <= 1) {
            layer[v] = 0;
            order.push_back(v);
        }
    }

    // 葉を外側から順に取り除く。同じ層の葉が隣り合う場合は両方が中心。
    for (int i = 0; i < int(order.size()); ++i) {
        int v = order[i];
        if (degree[v] == -1) continue;
        degree[v] = -1;
        int p = -1;
        for (int u : g[v]) {
            assert(0 <= u && u < n);
            if (degree[u] != -1) p = u;
        }
        if (p != -1 && layer[p] != layer[v]) {
            children[p].push_back(v);
            if (--degree[p] == 1) {
                layer[p] = layer[v] + 1;
                order.push_back(p);
            }
        } else if (root != -1) {
            children[n].push_back(v);
        } else {
            // 成分ごとに仮の頂点を置き、中心が 2 つなら中心間の辺を分割する。
            children[n].push_back(int(children.size()));
            children.push_back({v});
            if (p != -1) {
                children.back().push_back(p);
                degree[p] = -1;
            }
        }
    }
    assert(int(order.size()) == n);
    for (int v = n + 1; v < int(children.size()); ++v) order.push_back(v);
    order.push_back(n);

    std::vector<int> id(children.size());
    std::vector<int> key;
    for (int v : order) {
        auto& c = children[v];
        std::sort(c.begin(), c.end(), [&](int x, int y) { return id[x] < id[y]; });
        key.clear();
        for (int u : c) key.push_back(id[u]);
        id[v] = dict.try_emplace(key, int(dict.size())).first->second;
    }

    // 子を ID 順に訪問すると、同じ位置の頂点同士が対応する。
    if (traversal) {
        order.clear();
        order.push_back(n);
        for (int i = 0; i < int(order.size()); ++i) {
            for (int u : children[order[i]]) order.push_back(u);
        }
        *traversal = std::move(order);
    }
    return id;
}

inline std::pair<bool, std::vector<int>> tree_iso_match(
    const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h, int root_g, int root_h) {
    if (g.size() != h.size()) return {false, {}};
    int n = int(g.size());
    std::map<std::vector<int>, int> dict;
    std::vector<int> x, y;
    int a = tree_iso_encode(g, root_g, dict, &x)[n];
    int b = tree_iso_encode(h, root_h, dict, &y)[n];
    if (a != b) return {false, {}};
    std::vector<int> p(n);
    for (int i = 0; i < int(x.size()); ++i) {
        if (x[i] < n) p[x[i]] = y[i];
    }
    return {true, std::move(p)};
}

}  // namespace internal

// 根付き木の同型判定。空でなければ指定した根同士を対応させる。
inline std::pair<bool, std::vector<int>> rooted_tree_isomorphism(
    const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h, int root_g = 0, int root_h = 0) {
    assert(g.empty() || (0 <= root_g && root_g < int(g.size())));
    assert(h.empty() || (0 <= root_h && root_h < int(h.size())));
    return internal::tree_iso_match(g, h, root_g, root_h);
}

// 森の同型判定。成分の順序は問わず、孤立点も 1 成分とする。
inline std::pair<bool, std::vector<int>> forest_isomorphism(
    const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h) {
    return internal::tree_iso_match(g, h, -1, -1);
}

// 根なし木の同型判定。
inline std::pair<bool, std::vector<int>> tree_isomorphism(
    const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h) {
    return forest_isomorphism(g, h);
}

// 木 g を root で根付け、各頂点を根とする部分木に 0 始まりの連番を付ける。空なら空を返す。
// 同じ呼び出し内でのみ、ID が等しいことと根付き部分木が同型であることが同値。
inline std::vector<int> subtree_ids(const std::vector<std::vector<int>>& g, int root = 0) {
    assert(g.empty() || (0 <= root && root < int(g.size())));
    std::map<std::vector<int>, int> dict;
    auto id = internal::tree_iso_encode(g, root, dict);
    id.resize(g.size());
    return id;
}
