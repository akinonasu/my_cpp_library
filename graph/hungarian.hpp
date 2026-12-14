#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// ハンガリー法。h 行 w 列の費用表から行・列が重ならない min(h, w) 個を選び、総費用を最小化する。
// {最小費用, 各行に割り当てた列} を返す。未割り当ては -1。空なら費用 0。費用は負でもよい。
// n = min(h, w), m = max(h, w)。m+1 は int に収まること。時間 O(n²m+h)、追加空間 O(h+w)。
inline std::pair<__int128_t, std::vector<int>> hungarian(const std::vector<std::vector<long>>& cost) {
    int h = int(cost.size()), w = h ? int(cost[0].size()) : 0;
    for (int i = 0; i < h; ++i) assert(int(cost[i].size()) == w);
    int n = std::min(h, w), m = std::max(h, w);
    std::vector<int> mate(h, -1);
    if (n == 0) return {0, std::move(mate)};

    // 縦長なら転置して読み、短い側の頂点を 1 つずつ増やす。列 m は探索の始点。
    using Wide = __int128_t;
    constexpr Wide inf = Wide(1) << 120;
    std::vector<Wide> u(n), v(m + 1);
    std::vector<int> row(m + 1, -1), prev(m);
    for (int i = 0; i < n; ++i) {
        row[m] = i;
        int j = m;
        std::vector<char> used(m + 1);
        std::vector<Wide> slack(m, inf);
        do {
            used[j] = true;
            int r = row[j], next = -1;
            Wide delta = inf;
            for (int k = 0; k < m; ++k) {
                if (used[k]) continue;
                Wide d = Wide(h <= w ? cost[r][k] : cost[k][r]) - u[r] - v[k];
                if (d < slack[k]) {
                    slack[k] = d;
                    prev[k] = j;
                }
                if (slack[k] < delta) {
                    delta = slack[k];
                    next = k;
                }
            }
            // 補正後の費用が 0 の辺で次の列に進めるようにポテンシャルを更新する。
            for (int k = 0; k <= m; ++k) {
                if (used[k]) {
                    u[row[k]] += delta;
                    v[k] -= delta;
                } else {
                    slack[k] -= delta;
                }
            }
            j = next;
        } while (row[j] != -1);

        for (; j != m; j = prev[j]) row[j] = row[prev[j]];
    }
    for (int j = 0; j < m; ++j) {
        if (row[j] == -1) continue;
        if (h <= w)
            mate[row[j]] = j;
        else
            mate[j] = row[j];
    }
    return {-v[m], std::move(mate)};
}
