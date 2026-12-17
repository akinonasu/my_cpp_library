#include "graph/functional_graph_push_sum.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> to(n);
    for (auto& v : to) {
        std::cin >> v;
        --v;
    }

    // 1 回渡した直後を初期状態にすれば、時刻 [0, k) が操作 1〜k 回後に対応する。
    std::vector<mint> first(n);
    for (int v = 0; v < n; ++v) {
        mint b;
        std::cin >> b;
        first[to[v]] += b;
    }
    auto total = functional_graph_push_sum(to, first, k);
    mint inv_k = mint(k).inv();
    for (int v = 0; v < n; ++v) {
        if (v) std::cout << ' ';
        std::cout << total[v] * inv_k;
    }
    std::cout << '\n';
}
