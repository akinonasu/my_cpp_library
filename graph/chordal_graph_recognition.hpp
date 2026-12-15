#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 単純無向グラフ（各辺を両端に記録、非連結可）の弦グラフ判定。時間・追加空間 O(n+m)。
// 弦グラフなら {true, 完全消去順序}。各頂点より後に並ぶ隣接頂点はクリークをなす。
// それ以外なら {false, 長さ 4 以上の誘導閉路}。始点は末尾に重ねない。空グラフは {true, {}}。
inline std::pair<bool, std::vector<int>> chordal_graph_recognition(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    std::vector<int> order, rank(n, -1);
    std::vector<std::vector<int>> sets(n);
    {
        // MCS: 選択済みの隣接頂点数が最大の頂点を選ぶ。古いバケットの要素は取り出すときに捨てる。
        std::vector<std::vector<int>> bucket(n);
        for (int v = 0; v < n; ++v) bucket[0].push_back(v);
        for (int top = 0; int(order.size()) < n;) {
            while (bucket[top].empty()) --top;
            int v = bucket[top].back();
            bucket[top].pop_back();
            if (rank[v] != -1) continue;
            rank[v] = int(order.size());
            order.push_back(v);
            for (int u : g[v]) {
                assert(0 <= u && u < n && u != v);
                if (rank[u] != -1) continue;
                sets[u].push_back(v);
                int k = int(sets[u].size());
                bucket[k].push_back(u);
                top = std::max(top, k);
            }
        }
    }

    // 各集合で最後に選んだ x と、他の全要素の隣接を一括検査する。
    // x 以前の検査に違反がなければ、x の先行隣接頂点はクリークなのでこれで十分。
    struct Conflict {
        int root, x, y;
    };
    auto find_conflict = [&]() {
        std::vector<std::vector<int>> group(n);
        for (int v = 0; v < n; ++v) {
            if (sets[v].size() < 2) continue;
            int x = sets[v][0];
            for (int y : sets[v])
                if (rank[x] < rank[y]) x = y;
            group[x].push_back(v);
        }
        Conflict bad{-1, -1, -1};
        std::vector<int> mark(n, -1);
        for (int x = 0; x < n; ++x) {
            if (group[x].empty()) continue;
            for (int y : g[x]) mark[y] = x;
            for (int v : group[x]) {
                if (bad.root != -1 && rank[bad.root] < rank[v]) continue;
                for (int y : sets[v]) {
                    if (y != x && mark[y] != x) {
                        bad = {v, x, y};
                        break;
                    }
                }
            }
        }
        return bad;
    };
    int v = find_conflict().root;
    if (v == -1) {
        std::reverse(order.begin(), order.end());
        return {true, std::move(order)};
    }

    // MCS の先頭部分もその誘導部分グラフの MCS。最初の違反 v を加えて初めて弦グラフでなくなる。
    // よって誘導閉路は v を通る。v の先行隣接頂点を除いた各成分について、境界の非隣接な 2 点を探す。
    std::vector<char> neighbor(n), seen(n);
    for (int u : sets[v]) neighbor[u] = true;
    for (auto& s : sets) s.clear();
    std::vector<int> q;
    for (int root : order) {
        if (root == v) break;
        if (neighbor[root] || seen[root]) continue;
        q.assign(1, root);
        seen[root] = true;
        for (int i = 0; i < int(q.size()); ++i) {
            for (int u : g[q[i]]) {
                if (rank[u] >= rank[v]) continue;
                if (neighbor[u]) {
                    sets[root].push_back(u);
                } else if (!seen[u]) {
                    seen[u] = true;
                    q.push_back(u);
                }
            }
        }
    }
    auto [root, x, y] = find_conflict();
    assert(root != -1);

    // v の隣接頂点を途中で通らない x-y 最短路に v を加える。最短なので弦はない。
    std::vector<int> parent(n, -1);
    parent[x] = x;
    q.assign(1, x);
    for (int i = 0; i < int(q.size()) && parent[y] == -1; ++i) {
        for (int u : g[q[i]]) {
            if (rank[u] >= rank[v] || parent[u] != -1 || (neighbor[u] && u != y)) continue;
            parent[u] = q[i];
            q.push_back(u);
        }
    }
    std::vector<int> cycle{v};
    for (int u = y; u != x; u = parent[u]) cycle.push_back(u);
    cycle.push_back(x);
    return {false, std::move(cycle)};
}
