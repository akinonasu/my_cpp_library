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
    for (int v = 1; v < n; ++v) {
        int p;
        std::cin >> p;
        --p;
        g[p].push_back(v);
        g[v].push_back(p);
    }
    std::vector<long> rest(n);
    std::vector<int> d(n);
    for (long& c : rest) std::cin >> c;
    for (int& x : d) std::cin >> x;

    // 頂点番号順とは限らないので、tree_order の逆順で子から親へ余ったアメを渡す。
    auto [order, parent] = tree_order(g);
    Combination<mint> comb;
    mint ans = 1;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        if (rest[v] < d[v]) {
            std::cout << 0 << '\n';
            return 0;
        }
        // 残る個数は子での選び方によらない。法を超える個数でも選ぶ側が小さいので C_large を使える。
        ans *= comb.C_large(rest[v], d[v]);
        if (parent[v] != -1) rest[parent[v]] += rest[v] - d[v];
    }
    std::cout << ans << '\n';
}
