#include "data_structure/persistent_binary_trie.hpp"
#include "graph/tree_dp.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u, --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto [order, parent] = tree_order(g);
    PersistentBinaryTrie<30> trie;  // A_i <= 10^9
    std::vector<int> version(n);
    for (int v : order) {
        // 親の版に自分の値を1個加える。兄弟の経路には影響しない。
        int prev = v == 0 ? 0 : version[parent[v]];
        version[v] = trie.insert(prev, a[v]);
    }

    std::vector<long> score(n);
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i], ver = version[v], len = trie.size(ver);
        if (v != 0 && g[v].size() == 1) {
            // 版0は空なので、差は根からこの葉までの値そのもの。
            auto kth = [&](int k) { return trie.kth_smallest(0, ver, k); };
            score[v] = (kth((len - 1) / 2) + kth(len / 2)) / 2;
        } else {
            // 訪れた頂点が奇数個なら次は太郎（最大）、偶数個なら次郎（最小）。
            bool maximize = len % 2 == 1;
            score[v] = maximize ? 0 : std::numeric_limits<long>::max();
            for (int u : g[v]) {
                if (u == parent[v]) continue;
                score[v] = maximize ? std::max(score[v], score[u]) : std::min(score[v], score[u]);
            }
        }
    }
    std::cout << score[0] << '\n';
}
