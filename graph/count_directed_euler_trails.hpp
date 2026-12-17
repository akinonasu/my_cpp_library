#pragma once
#include <cassert>
#include <vector>
#include "../math/matrix.hpp"
#include "../math/modint.hpp"

// 有向グラフで start から goal まで全辺を 1 回ずつ通る辺列を数える。両端は [0,n)。
// 平行辺・自己ループも 1 本ずつ区別し、閉路も先頭辺は固定せず回転を区別する。
// 辺がなければ start == goal のときだけ 1。Mint は素数法の ModInt などの体。
// 頂点数 n・辺数 m は int に収まること。孤立点を除く頂点数を k とし、時間 O(n+m+k^3)、追加空間 O(n+k^2)。
template <class Mint = mint>
Mint count_directed_euler_trails(const std::vector<std::vector<int>>& g, int start, int goal) {
    int n = int(g.size());
    assert(0 <= start && start < n && 0 <= goal && goal < n);
    if (g[start].empty()) {
        for (const auto& row : g) {
            if (!row.empty()) return 0;
        }
        return start == goal ? 1 : 0;
    }

    std::vector<int> in(n), id(n, -1);
    for (const auto& row : g) {
        for (int v : row) {
            assert(0 <= v && v < n);
            ++in[v];
        }
    }
    int size = 0;
    for (int u = 0; u < n; ++u) {
        int out = int(g[u].size());
        if (out - in[u] != (u == start) - (u == goal)) return 0;
        if (u != goal && out > 0) id[u] = size++;
    }

    // BEST 定理。goal 以外では最後に出る辺を 1 本ずつ残し、残りの出辺を自由に並べる。
    // 残した辺が goal に向かう全域木になる選び方は、出次数ラプラシアンの goal を除いた主小行列式。
    Matrix<Mint> lap(size, size);
    Mint ways = 1;
    for (int u = 0; u < n; ++u) {
        if (g[u].empty()) continue;
        int free_edges = int(g[u].size()) - (u != goal);
        for (int i = free_edges; i > 1; --i) ways *= i;
        if (u == goal) continue;
        int i = id[u];
        for (int v : g[u]) {
            if (u == v) continue;
            lap[i][i] += 1;
            if (v != goal) lap[i][id[v]] -= 1;
        }
    }
    return ways * lap.det();
}
