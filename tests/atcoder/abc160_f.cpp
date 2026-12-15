#include "graph/tree_dp.hpp"
#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    struct Orders {
        int size;
        mint1000000007 ways;
    };
    Combination<mint1000000007> comb(n + 1);
    auto empty = [] { return Orders{0, 1}; };
    // 各部分木内の順序を保ったまま混ぜる。a の頂点を置く位置を選べばよい。
    auto merge = [&](Orders a, Orders b) {
        int size = a.size + b.size;
        return Orders{size, a.ways * b.ways * comb.C(size, a.size)};
    };
    // 親はどの子よりも先に書くので、先頭に加えても通り数は変わらない。
    auto put_vertex = [](Orders children, int) { return Orders{children.size + 1, children.ways}; };
    for (auto ans : rerooting(g, empty, merge, put_vertex)) std::cout << ans.ways << '\n';
}
