#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 一般無向グラフの最大マッチング（Edmonds の花算法）。各辺を両端に記録する。
// 多重辺も可。自己ループは使わない。{小さい頂点, 大きい頂点} を前者の昇順で返す。
// 空グラフでは空。時間 O(n(n²+m))（単純グラフなら O(n³)）、追加空間 O(n)。
inline std::vector<std::pair<int, int>> general_matching(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    std::vector<int> mate(n, -1), parent(n), base(n), queue;
    std::vector<char> outer(n), marked(n);

    // 同じ交互木の偶数深さ同士を結ぶ辺でできる奇閉路を、共通祖先へ縮約する。
    auto shrink = [&](int a, int b) {
        std::fill(marked.begin(), marked.end(), false);
        for (int x = base[a]; ; x = base[parent[mate[x]]]) {
            marked[x] = true;
            if (mate[x] == -1) break;
        }
        int top = base[b];
        while (!marked[top]) top = base[parent[mate[top]]];

        // 閉路上のどの頂点からでも増加路を復元できるよう、逆向きの親も記録する。
        std::fill(marked.begin(), marked.end(), false);
        auto climb = [&](int x, int prev) {
            while (base[x] != top) {
                int y = mate[x];
                marked[base[x]] = marked[base[y]] = true;
                parent[x] = prev;
                prev = y;
                x = parent[y];
            }
        };
        climb(a, b);
        climb(b, a);
        for (int v = 0; v < n; ++v) {
            if (!marked[base[v]]) continue;
            base[v] = top;
            if (!outer[v]) {
                outer[v] = true;
                queue.push_back(v);
            }
        }
    };

    auto augment = [&](int root) {
        std::iota(base.begin(), base.end(), 0);
        std::fill(parent.begin(), parent.end(), -1);
        std::fill(outer.begin(), outer.end(), false);
        queue.assign(1, root);
        outer[root] = true;
        for (int i = 0; i < int(queue.size()); ++i) {
            int v = queue[i];
            for (int u : g[v]) {
                assert(0 <= u && u < n);
                if (base[v] == base[u] || mate[v] == u) continue;
                if (outer[u]) {
                    shrink(v, u);
                } else if (parent[u] == -1) {
                    parent[u] = v;
                    if (mate[u] == -1) {
                        // 未マッチの終点から根へ交互路を反転する。
                        while (u != -1) {
                            int p = parent[u], next = mate[p];
                            mate[u] = p;
                            mate[p] = u;
                            u = next;
                        }
                        return;
                    }
                    outer[mate[u]] = true;
                    queue.push_back(mate[u]);
                }
            }
        }
    };

    for (int v = 0; v < n; ++v)
        if (mate[v] == -1) augment(v);
    std::vector<std::pair<int, int>> pairs;
    for (int v = 0; v < n; ++v)
        if (v < mate[v]) pairs.emplace_back(v, mate[v]);
    return pairs;
}
