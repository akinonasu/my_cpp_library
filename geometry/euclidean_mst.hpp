#pragma once
#include <algorithm>
#include <cmath>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>
#include "../data_structure/unionfind/unionfind.hpp"
#include "geometry.hpp"

// 平面上の点をユークリッド距離で結ぶ最小全域木。辺の選択は整数で厳密に行い、総距離だけ近似する。
// 各座標の絶対値は 10^9 以下、6n は int に収まること。空・1 点なら総距離 0、辺なし。
// 重複点も別頂点として扱う。時間 O(n log(n+1))、追加空間 O(n)。
struct EuclideanMst {
    long double cost = 0;
    std::vector<std::pair<int, int>> edges; // 元の添字 {i, j}（i < j）
};

inline EuclideanMst euclidean_mst(const std::vector<Point>& points) {
    int n = int(points.size());
    if (n < 2) return {};
    EuclideanMst ans;
    UnionFind uf(n);
    std::vector<int> order(n), ids;
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return points[i] != points[j] ? points[i] < points[j] : i < j;
    });
    for (int i : order) {
        if (!ids.empty() && points[ids.back()] == points[i]) {
            uf.merge(ids.back(), i);
            ans.edges.emplace_back(ids.back(), i);
        } else {
            ids.push_back(i);
        }
    }
    int m = int(ids.size());
    if (m < 2) return ans;

    // ドロネー三角形分割の各辺を逆向きの半辺 e, e^1 で表す。
    // 同じ始点の周りを next で反時計回りに巡り、削除した 2 枠は再利用する。
    struct Arc {
        int from, prev, next;
    };
    std::vector<Arc> arcs;
    arcs.reserve(6 * m);
    int unused = -1;
    auto make_edge = [&](int u, int v) {
        int e = unused;
        if (e == -1) {
            e = int(arcs.size());
            arcs.resize(e + 2);
        } else {
            unused = arcs[e].from;
        }
        arcs[e] = {u, e, e};
        arcs[e ^ 1] = {v, e ^ 1, e ^ 1};
        return e;
    };
    auto to = [&](int e) { return arcs[e ^ 1].from; };
    auto link = [&](int a, int b) {
        arcs[a].next = b;
        arcs[b].prev = a;
    };
    auto insert = [&](int e, int after) {
        link(e, arcs[after].next);
        link(after, e);
    };
    auto remove = [&](int e) {
        link(arcs[e].prev, arcs[e].next);
        link(arcs[e ^ 1].prev, arcs[e ^ 1].next);
        e &= ~1;
        arcs[e] = {unused, -1, -1};
        unused = e;
    };
    // a の直後と b の直前に、両始点を結ぶ辺を差し込む。
    auto connect = [&](int a, int b) {
        int e = make_edge(arcs[a].from, arcs[b].from);
        insert(e, a);
        insert(e ^ 1, arcs[b].prev);
        return e;
    };
    auto turn = [&](int a, int b, int c) {
        return orientation(points[a], points[b], points[c]);
    };
    // 反時計回りの三角形 abc の外接円の内部に d があるか。円周上なら既存の辺を残す。
    auto inside = [&](int a, int b, int c, int d) {
        Point x = points[a] - points[d], y = points[b] - points[d], z = points[c] - points[d];
        return dot_wide(x, x) * cross_wide(y, z) + dot_wide(y, y) * cross_wide(z, x) + dot_wide(z, z) * cross_wide(x, y) > 0;
    };
    // 下側凸包の左端・右端から隣へ向かう半辺を返す。
    auto build = [&](this auto&& self, int l, int r) -> std::pair<int, int> {
        if (r - l <= 3) {
            int a = ids[l], b = ids[l + 1];
            int e = make_edge(a, b);
            if (r - l == 2) return {e, e ^ 1};
            int c = ids[l + 2], f = make_edge(b, c);
            insert(f, e ^ 1);
            int dir = turn(a, b, c);
            if (dir != 0) {
                int g = connect(e, f ^ 1);
                if (dir < 0) return {g, g ^ 1};
            }
            return {e, f ^ 1};
        }
        int mid = (l + r) / 2;
        auto [first, x] = self(l, mid);
        auto [y, last] = self(mid, r);

        // 左右の下側凸包をたどって下側共通接線を求める。
        while (true) {
            int a = arcs[x].from, b = arcs[y].from;
            if (turn(a, b, to(x)) < 0)
                x = arcs[x ^ 1].prev;
            else if (turn(a, b, to(y)) < 0)
                y = arcs[y ^ 1].next;
            else
                break;
        }
        int base = connect(x, y);
        if (arcs[x].from == ids[l]) first = base;
        if (arcs[y].from == ids[r - 1]) last = base ^ 1;
        while (true) {
            int a = arcs[base].from, b = to(base);
            // 基辺の上側を下から埋める。次の点を外接円内に含む辺は取り除く。
            auto candidate = [&](bool left) {
                auto step = [&](int e) { return left ? arcs[e].next : arcs[e].prev; };
                int e = step(left ? base : (base ^ 1));
                while (turn(a, b, to(e)) > 0) {
                    int next = step(e);
                    if (!inside(a, b, to(e), to(next))) return e;
                    remove(e);
                    e = next;
                }
                return -1;
            };
            int u = candidate(true), v = candidate(false);
            if (u == -1 && v == -1) break;
            if (u == -1 || (v != -1 && inside(a, b, to(u), to(v))))
                base = connect(base, v ^ 1);
            else
                base = connect(u ^ 1, base ^ 1);
        }
        return {first, last};
    };
    build(0, m);

    // 最小全域木の辺は直径円内と円周上に他の点がなく、必ず分割に含まれる。
    // 距離の二乗で比較しても Kruskal 法の順序は変わらない。
    std::vector<std::tuple<long, int, int>> edges;
    edges.reserve(arcs.size() / 2);
    for (int e = 0; e < int(arcs.size()); e += 2) {
        if (arcs[e].next == -1) continue;
        int a = arcs[e].from, b = to(e);
        if (a > b) std::swap(a, b);
        edges.emplace_back(long(squared_distance(points[a], points[b])), a, b);
    }
    std::sort(edges.begin(), edges.end());
    for (auto [d, i, j] : edges) {
        if (!uf.merge(i, j)) continue;
        ans.edges.emplace_back(i, j);
        ans.cost += std::sqrt(static_cast<long double>(d));
        if (uf.count() == 1) break;
    }
    return ans;
}
