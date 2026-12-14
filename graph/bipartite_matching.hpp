#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 二部グラフの最大マッチングを Hopcroft–Karp 法で求める。g は左から右への隣接リスト。
// 左右をそれぞれ 0 から番号付けし、右の頂点数を right_size で指定する。多重辺も可。
// {左, 右} の組を左の昇順で返す。一致なしは空。両側の総頂点数 n、辺数 m として
// 時間 O((n+m)√n)、追加空間 O(n)。再帰は使わない。
inline std::vector<std::pair<int, int>> bipartite_matching(const std::vector<std::vector<int>>& g, int right_size) {
    assert(right_size >= 0);
    int n = int(g.size());
    std::vector<int> left(n, -1), right(right_size, -1), level(n), next(n), queue, path;
    while (true) {
        // 未マッチの左頂点から交互路をたどり、最短増加路の最後の左頂点の深さを求める。
        queue.clear();
        std::fill(level.begin(), level.end(), -1);
        for (int v = 0; v < n; ++v) {
            if (left[v] != -1) continue;
            level[v] = 0;
            queue.push_back(v);
        }
        int last = -1;
        for (int i = 0; i < int(queue.size()) && last == -1; ++i) {
            int v = queue[i];
            for (int u : g[v]) {
                assert(0 <= u && u < right_size);
                int w = right[u];
                if (w == -1) {
                    last = level[v];
                    break;
                }
                if (level[w] != -1) continue;
                level[w] = level[v] + 1;
                queue.push_back(w);
            }
        }
        if (last == -1) break;

        std::fill(next.begin(), next.end(), 0);
        for (int s = 0; s < n; ++s) {
            if (left[s] != -1) continue;
            path.push_back(s);
            while (!path.empty()) {
                int v = path.back();
                if (next[v] == int(g[v].size())) {
                    level[v] = -1;
                    path.pop_back();
                    continue;
                }
                int u = g[v][next[v]++];
                assert(0 <= u && u < right_size);
                int w = right[u];
                if (w != -1) {
                    if (level[v] < last && level[w] == level[v] + 1) path.push_back(w);
                } else if (level[v] == last) {
                    // 終点側から辺を交互に入れ替える。使った頂点はこの回の探索から外す。
                    while (!path.empty()) {
                        int x = path.back();
                        path.pop_back();
                        level[x] = -1;
                        right[u] = x;
                        std::swap(left[x], u);
                    }
                }
            }
        }
    }

    std::vector<std::pair<int, int>> pairs;
    for (int v = 0; v < n; ++v) {
        if (left[v] != -1) pairs.emplace_back(v, left[v]);
    }
    return pairs;
}
