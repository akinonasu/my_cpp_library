#include "graph/tree_mo.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> x(n);
    for (int& value : x) std::cin >> value;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<std::pair<int, int>> queries(q);
    std::vector<int> a(q), b(q), answer(q);
    for (int i = 0; i < q; ++i) {
        auto& [s, t] = queries[i];
        std::cin >> s >> t >> a[i] >> b[i];
        --s;
        --t;
    }

    // at_least[k] はパス上で k 回以上現れる値の種類数。頻度が 1 変わると境界 1 つだけが動く。
    std::vector<int> count(n + 1), at_least(n + 2);
    auto add = [&](int v) { ++at_least[++count[x[v]]]; };
    auto remove = [&](int v) { --at_least[count[x[v]]--]; };
    tree_mo(g, queries, add, remove, [&](int i) { answer[i] = at_least[a[i]] - at_least[b[i] + 1]; });
    for (int ans : answer) std::cout << ans << '\n';
}
