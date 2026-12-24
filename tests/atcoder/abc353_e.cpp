#include "string/trie.hpp"
#include "math/choose2.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Trie<> trie;
    for (int i = 0; i < n; ++i) {
        std::string s;
        std::cin >> s;
        trie.insert(s);
    }

    // 各ペアの LCP 長は共通する空でない接頭辞の個数。根を除く各ノードでペアを数える。
    long ans = 0;
    for (int v = 1; v < trie.node_count(); ++v) {
        long count = trie.nodes[v].subtree_count;
        ans += choose2(count);
    }
    std::cout << ans << '\n';
}
