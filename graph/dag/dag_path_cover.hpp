#pragma once
#include <utility>
#include <vector>
#include "../matching/bipartite_matching.hpp"
#include "topological_sort.hpp"

// DAG の全頂点をちょうど 1 回ずつ通る最少本数の有向パスを始点の昇順で返す。単独の頂点も 1 本。
// 戻り値は {成否, パスごとの頂点列}。閉路があれば {false, {}}、空なら {true, {}}。多重辺も可。
// 頂点数 n、辺数 m は int に収まること。時間 O((n+m)√n)、追加空間 O(n)。
inline std::pair<bool, std::vector<std::vector<int>>> dag_path_cover(const std::vector<std::vector<int>>& g) {
    if (!topological_sort(g).first) return {false, {}};
    int n = int(g.size());
    // 左右に頂点を複製し、直後・直前の頂点をそれぞれ高々 1 つ選ぶ。
    // DAG なので選んだ辺で閉路はできず、辺を 1 本使うごとにパスが 1 本減る。
    std::vector<int> next(n, -1);
    std::vector<char> has_prev(n);
    for (auto [v, u] : bipartite_matching(g, n)) {
        next[v] = u;
        has_prev[u] = true;
    }

    std::vector<std::vector<int>> paths;
    for (int s = 0; s < n; ++s) {
        if (has_prev[s]) continue;
        paths.emplace_back();
        for (int v = s; v != -1; v = next[v]) paths.back().push_back(v);
    }
    return {true, std::move(paths)};
}
