#include "data_structure/unionfind/rollback_parity_unionfind.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    RollbackParityUnionFind uf(n);
    // 根と同色・異色の頂点数。成分ごとに少ない方を黒にする。
    std::vector<std::array<int, 2>> count(n, {1, 0});
    auto cost = [&](int r) { return std::min(count[r][0], count[r][1]); };
    int answer = 0;
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        int a = uf.leader(u), b = uf.leader(v);
        uf.merge(u, v, 1);
        if (a != b && uf.consistent()) {
            answer -= cost(a) + cost(b);
            // 併合後の根を a とし、元の根同士が異色なら b 側を反転して足す。
            if (uf.leader(u) != a) std::swap(a, b);
            int flip = uf.parity(a, b);
            for (int c = 0; c < 2; ++c) count[a][c] += count[b][c ^ flip];
            answer += cost(a);
        }
        std::cout << (uf.consistent() ? answer : -1) << '\n';
    }
}
