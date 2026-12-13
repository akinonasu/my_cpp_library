#pragma once
#include <algorithm>
#include <cstdint>
#include <map>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>
#include "../geometry.hpp"

// 平面上の点をマンハッタン距離で結ぶ最小全域木。重複点も別頂点として扱う。
// 座標は long 全域、点数 n は int に収まること。空・1 点は費用 0、辺なし。
// 時間 O(n log(n+1))、追加空間 O(n)。同じ費用の木が複数あればそのうち 1 つを返す。
struct ManhattanMst {
    __int128_t cost = 0;
    std::vector<std::pair<int, int>> edges;  // 元の添字 {i, j}（i < j）
};

inline ManhattanMst manhattan_mst(const std::vector<Point>& points) {
    int n = int(points.size());
    if (n < 2) return {};
    using Wide = __int128_t;
    std::vector<Wide> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        x[i] = points[i].x;
        y[i] = points[i].y;
    }
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::vector<std::tuple<Wide, int, int>> candidates;
    // 無向なので 45 度の領域 4 方向について、各点からその領域の最近点だけを取る。
    for (int dir = 0; dir < 4; ++dir) {
        std::sort(order.begin(), order.end(), [&](int i, int j) {
            return x[i] + y[i] < x[j] + y[j];
        });
        // 未確定の点は y の降順に見ると x-y が増加する。
        std::map<Wide, int> active;
        for (int i : order) {
            auto it = active.lower_bound(-y[i]);
            while (it != active.end()) {
                int j = it->second;
                Wide dx = x[i] - x[j], dy = y[i] - y[j];
                if (dx < dy) break;  // j から見て 0 <= dy <= dx のときだけ候補
                candidates.emplace_back(dx + dy, std::min(i, j), std::max(i, j));
                it = active.erase(it);
            }
            active[-y[i]] = i;
        }
        if (dir % 2 == 0) x.swap(y);
        else for (auto& a : x) a = -a;
    }

    // 候補辺に Kruskal 法を適用する。
    std::sort(candidates.begin(), candidates.end());
    std::vector<int> parent(n, -1);
    auto leader = [&](int v) {
        while (parent[v] >= 0) {
            if (parent[parent[v]] >= 0) parent[v] = parent[parent[v]];
            v = parent[v];
        }
        return v;
    };
    ManhattanMst ans;
    for (auto [cost, i, j] : candidates) {
        int a = leader(i), b = leader(j);
        if (a == b) continue;
        if (parent[a] > parent[b]) std::swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
        ans.cost += cost;
        ans.edges.emplace_back(i, j);
        if (int(ans.edges.size()) == n - 1) break;
    }
    return ans;
}
