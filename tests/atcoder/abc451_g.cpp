#include "data_structure/binary_trie.hpp"
#include "math/xor_basis.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m, k;
        std::cin >> n >> m >> k;
        std::vector<std::vector<std::pair<int, int>>> graph(n);
        for (int i = 0; i < m; ++i) {
            int u, v, w;
            std::cin >> u >> v >> w;
            --u, --v;
            graph[u].emplace_back(v, w);
            graph[v].emplace_back(u, w);
        }

        // d[v] は探索木で根から v まで進んだ XOR。別の辺を通ると閉路の XOR だけ変わる。
        std::vector<int> d(n, -1), stack{0};
        d[0] = 0;
        XorBasis32 cycles;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            for (auto [v, w] : graph[u]) {
                if (d[v] == -1) {
                    d[v] = d[u] ^ w;
                    stack.push_back(v);
                } else if (u < v) {
                    cycles.insert(d[u] ^ w ^ d[v]);
                }
            }
        }

        // min_xor は基底のピボットを上から消す線形写像。正規化後の 2 値の XOR が最小歩道重み。
        BinaryTrie<30> seen;
        long ans = 0;
        for (int x : d) {
            int z = cycles.min_xor(x);
            seen.xor_all(z);
            ans += seen.count_less(long(k) + 1);
            seen.xor_all(z); // 元に戻してから次の頂点を登録する。
            seen.insert(z);
        }
        std::cout << ans << '\n';
    }
}
