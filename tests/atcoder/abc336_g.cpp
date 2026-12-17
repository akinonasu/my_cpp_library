#include "graph/count_directed_euler_trails.hpp"
#include "math/combination.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 4 ビットの出現 1 回を、前 3 ビットから後ろ 3 ビットへの辺 1 本にする。
    std::vector<std::vector<int>> g(8);
    std::vector<int> balance(8);
    Combination<mint> comb;
    mint factor = 1;
    for (int mask = 0; mask < 16; ++mask) {
        int x;
        std::cin >> x;
        int u = mask >> 1, v = mask & 7;
        g[u].insert(g[u].end(), x, v);
        balance[u] += x;
        balance[v] -= x;
        factor *= comb.inv_fact(x);  // 同じ 4 ビットの辺を区別しない。
    }

    // 開いた道なら次数差で両端が決まる。次数差が不正ならライブラリが 0 を返す。
    int start = -1, goal = -1;
    for (int u = 0; u < 8; ++u) {
        if (balance[u] > 0) start = u;
        if (balance[u] < 0) goal = u;
    }
    mint ans = 0;
    if (start == -1) {
        // 閉路でも先頭 3 ビットが違えば別の数列なので、始点ごとに足す。
        for (int u = 0; u < 8; ++u) ans += count_directed_euler_trails(g, u, u);
    } else {
        ans = count_directed_euler_trails(g, start, goal);
    }
    std::cout << ans * factor << '\n';
}
