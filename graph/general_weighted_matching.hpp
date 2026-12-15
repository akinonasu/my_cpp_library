#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>

// 一般無向グラフの最大重みマッチング。{重みの総和, 採用した辺の両端 (u < v) を u の昇順に並べた列}。
// 片方向の記録も可。多重辺は最大のものだけ残し、自己辺と重み 0 以下の辺は使わない。空なら {0, {}}。
// 辺数は最大化しない。Edmonds の花算法と主双対法で時間 O(n³+m)、追加空間 O(n²)。2n は int に収める。
inline std::pair<__int128_t, std::vector<std::pair<int, int>>> general_weighted_matching(const std::vector<std::vector<std::pair<int, long>>>& g) {
    using Wide = __int128_t;
    struct Edge {
        int from = -1, to = -1;
        long weight = 0;
        Edge reverse() const { return {to, from, weight}; }
    };
    int n = int(g.size()), size = n + n / 2; // 1 回の縮約で最外の花は 2 個以上減る。
    std::vector<std::vector<Edge>> link(size, std::vector<Edge>(size));
    long largest = 0;
    for (int u = 0; u < n; ++u) {
        for (auto [v, w] : g[u]) {
            assert(0 <= v && v < n);
            if (u == v || w <= link[u][v].weight) continue;
            link[u][v] = {u, v, w};
            link[v][u] = {v, u, w};
            largest = std::max(largest, w);
        }
    }
    if (!largest) return {};

    // 0..n-1 は元の頂点、n 以降は奇閉路を縮約した花。base は花の内部で唯一未マッチの頂点。
    // top は最外の花、parent は直上の花（-1 は最外、-2 は未使用）。
    struct Part {
        int id;
        Edge next;
    };
    std::vector<std::vector<Part>> ring(size);
    std::vector<int> mate(n, -1), top(n), base(size), parent(size, -2);
    std::iota(top.begin(), top.end(), 0);
    std::iota(base.begin(), base.end(), 0);
    std::fill_n(parent.begin(), n, -1);
    auto assign_top = [&](this auto&& self, int x, int b) -> void {
        if (x < n) top[x] = b;
        for (auto p : ring[x]) self(p.id, b);
    };

    // 頂点の双対変数だけ 2 倍。別々の花を結ぶ辺は、両端の値だけで余裕を計算できる。
    // link[a][b] は a, b 間で余裕最小の実辺。花の中では全頂点の変化量が等しいので代表辺が変わらない。
    std::vector<Wide> dual(size);
    std::fill_n(dual.begin(), n, largest);
    auto slack = [&](Edge e) { return dual[e.from] + dual[e.to] - 2 * Wide(e.weight); };
    auto relax = [&](Edge& best, Edge e) {
        if (e.from != -1 && (best.from == -1 || slack(e) < slack(best))) best = e;
    };
    enum Side {
        unseen,
        even,
        odd
    };
    std::vector<Side> side(size);
    std::vector<Edge> entry(size), best(size);
    // 交互木の偶数深さから各花へ入る最小余裕の辺を更新する。縮約・展開で現れた花だけ入辺を探し直す。
    auto scan = [&](int a, bool fresh) {
        if (fresh) best[a] = {};
        for (int b = 0; b < size; ++b) {
            if (parent[b] != -1 || b == a) continue;
            if (fresh && side[b] == even) relax(best[a], link[a][b].reverse());
            if (side[a] == even && side[b] != odd) relax(best[b], link[a][b]);
        }
    };

    // 花の中で v を空ける。先頭の部分以外を (1,2), (3,4), ... と組む。
    auto expose = [&](this auto&& self, int b, int v) -> void {
        if (base[b] == v) return;
        auto& r = ring[b];
        int child = v;
        while (parent[child] != b) child = parent[child];
        auto first = std::find_if(r.begin(), r.end(), [&](Part p) { return p.id == child; });
        std::rotate(r.begin(), first, r.end());
        base[b] = v;
        self(child, v);
        for (int i = 1; i < int(r.size()); i += 2) {
            int x = r[i].next.from, y = r[i].next.to;
            self(r[i].id, x);
            self(r[i + 1].id, y);
            mate[x] = y;
            mate[y] = x;
        }
    };
    // 異なる木を結ぶ辺の両端からそれぞれ根まで、交互路を反転する。
    auto flip = [&](int x, int y) {
        while (true) {
            int b = top[x], prev = mate[base[b]];
            expose(b, x);
            mate[x] = y;
            if (prev == -1) break;
            int a = top[prev];
            x = entry[a].from;
            y = entry[a].to;
            expose(a, y);
            mate[y] = x;
        }
    };

    // 同じ木の偶数深さを結ぶとき、共通祖先を先頭に奇閉路の順で子と実辺を保存する。
    auto shrink = [&](Edge e, int ancestor) {
        int b = n;
        while (parent[b] != -2) ++b;
        auto& r = ring[b];
        auto climb = [&](int x) {
            while (x != ancestor) {
                int u = base[x], v = mate[u], a = top[v];
                r.push_back({x, link[u][v]});
                r.push_back({a, entry[a].reverse()});
                x = top[entry[a].from];
            }
        };
        climb(top[e.from]);
        std::reverse(r.begin(), r.end());
        for (auto& part : r) {
            part.next = part.next.reverse();
            part.id = top[part.next.from];
        }
        r.push_back({top[e.from], e});
        climb(top[e.to]);
        for (auto part : r) parent[part.id] = b;
        parent[b] = -1;
        base[b] = base[ancestor];
        dual[b] = 0;
        side[b] = even;
        assign_top(b, b);
        // 後で他の花を展開できるよう、縮約中の部分との間の辺も集約する。
        for (int i = 0; i < size; ++i) {
            if (parent[i] == -2 || top[base[i]] == b) continue;
            Edge edge;
            for (auto part : r) relax(edge, link[part.id][i]);
            link[b][i] = edge;
            link[i][b] = edge.reverse();
        }
        scan(b, true);
    };

    // 奇数深さの花の双対変数が 0 になったら、進入点から先頭まで偶数本の辺をたどって交互木に戻す。
    auto expand = [&](int b) {
        auto& r = ring[b];
        for (auto p : r) {
            parent[p.id] = -1;
            side[p.id] = unseen;
            assign_top(p.id, p.id);
        }
        parent[b] = -2;
        Edge in = entry[b];
        int i = 0, len = int(r.size());
        while (r[i].id != top[in.to]) ++i;
        int dir = i % 2 ? 1 : -1;
        while (true) {
            side[r[i].id] = odd;
            entry[r[i].id] = in;
            if (i == 0) break;
            i += dir;
            side[r[i].id] = even;
            int j = (i + dir) % len;
            in = dir == 1 ? r[i].next : r[j].next.reverse();
            i = j;
        }
        for (auto p : r)
            if (side[p.id] != odd) scan(p.id, true);
        r.clear();
    };

    auto up = [&](int x) {
        int v = mate[base[x]];
        return v == -1 ? -1 : top[entry[top[v]].from];
    };
    auto augment = [&]() {
        std::fill(side.begin(), side.end(), unseen);
        std::fill(best.begin(), best.end(), Edge{});
        for (int v = 0; v < n; ++v) {
            if (mate[v] != -1) continue;
            side[top[v]] = even;
            scan(top[v], false);
        }
        while (true) {
            // 偶数同士の辺の余裕は 2 倍の速さで減る。未マッチの頂点の値が 0 なら最適。
            Wide delta = *std::min_element(dual.begin(), dual.begin() + n);
            int b = -1;
            for (int x = 0; x < size; ++x) {
                if (parent[x] != -1) continue;
                if (side[x] == odd ? x < n : best[x].from == -1) continue;
                Wide d = side[x] == odd ? dual[x] : slack(best[x]) / (side[x] == even ? 2 : 1);
                if (d < delta) {
                    delta = d;
                    b = x;
                    if (!d) break;
                }
            }
            if (b == -1) return false;
            for (int v = 0; v < n; ++v) {
                if (side[top[v]] == even) dual[v] -= delta;
                if (side[top[v]] == odd) dual[v] += delta;
            }
            for (int x = n; x < size; ++x) {
                if (parent[x] != -1) continue;
                if (side[x] == even) dual[x] += delta;
                if (side[x] == odd) dual[x] -= delta;
            }
            if (side[b] == odd) {
                expand(b);
            } else if (side[b] == unseen) {
                side[b] = odd;
                entry[b] = best[b];
                int x = top[mate[base[b]]];
                side[x] = even;
                scan(x, false);
            } else {
                Edge e = best[b];
                std::vector<char> seen(size);
                for (int x = top[e.from]; x != -1; x = up(x)) seen[x] = true;
                int a = b;
                while (a != -1 && !seen[a]) a = up(a);
                if (a == -1) {
                    flip(e.from, e.to);
                    flip(e.to, e.from);
                    return true;
                }
                shrink(e, a);
            }
        }
    };
    while (augment()) {
        // 増加路を 1 本ずつ反転する。
    }
    Wide total = 0;
    std::vector<std::pair<int, int>> pairs;
    for (int v = 0; v < n; ++v) {
        if (v >= mate[v]) continue;
        total += link[v][mate[v]].weight;
        pairs.emplace_back(v, mate[v]);
    }
    return {total, std::move(pairs)};
}
