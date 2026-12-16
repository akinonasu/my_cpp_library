#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
#include "scc.hpp"

// 有向グラフで各 (s, t) の s から t への到達可否を入力順に返す。長さ 0 の道も可。
// 頂点番号は 0 始まり。頂点数 n、辺数 m、クエリ数 q は int に収まること。
// 縮約 DAG を k 頂点 e 辺、未確定のクエリの始点・終点の成分の種類数の小さい方を d とする。
// 時間 O(n+m+q+(k+e)⌈d/64⌉)、追加空間 O(n+m+q)。
inline std::vector<bool> batch_reachability(const std::vector<std::vector<int>>& g, const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    StronglyConnectedComponents scc(g);
    int k = scc.size(), q = int(queries.size());
    std::vector<bool> ans(q);
    std::vector<char> source(k), target(k);
    for (int i = 0; i < q; ++i) {
        auto [s, t] = queries[i];
        int a = scc[s], b = scc[t];
        // 成分番号はトポロジカル順なので、逆順には進めない。
        if (a == b) ans[i] = true;
        if (a < b) source[a] = target[b] = true;
    }

    // 終点の種類が少なければ、辺とクエリを両方反転する。
    bool backward = std::count(source.begin(), source.end(), 1) > std::count(target.begin(), target.end(), 1);
    std::vector<int> starts;
    std::vector<std::vector<std::pair<int, int>>> by_start(k);
    for (int i = 0; i < q; ++i) {
        auto [s, t] = queries[i];
        int a = scc[s], b = scc[t];
        if (a >= b) continue;
        if (backward) std::swap(a, b);
        if (by_start[a].empty()) starts.push_back(a);
        by_start[a].emplace_back(b, i);
    }
    if (starts.empty()) return ans;

    // 縮約 DAG の各辺を、1 回の走査で伝播できる順に重複なく並べる。
    std::vector<std::pair<int, int>> edges;
    std::vector<int> last(k, -1);
    for (int i = 0; i < k; ++i) {
        int a = backward ? k - 1 - i : i;
        for (int u : scc.scc()[a]) {
            for (int v : g[u]) {
                int b = scc[v];
                if (a == b || last[b] == a) continue;
                last[b] = a;
                if (backward) edges.emplace_back(b, a);
                else edges.emplace_back(a, b);
            }
        }
    }

    // 各成分に到達できる始点の集合を 64 個ずつビットで持つ。
    std::vector<std::uint64_t> mask(k);
    for (int l = 0; l < int(starts.size());) {
        int len = std::min(64, int(starts.size()) - l);
        std::fill(mask.begin(), mask.end(), 0);
        for (int j = 0; j < len; ++j) mask[starts[l + j]] = std::uint64_t(1) << j;
        for (auto [a, b] : edges) mask[b] |= mask[a];
        for (int j = 0; j < len; ++j) {
            for (auto [b, i] : by_start[starts[l + j]]) ans[i] = (mask[b] >> j) & 1;
        }
        l += len;
    }
    return ans;
}
