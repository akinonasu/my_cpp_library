#include "string/trie.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::string> words(n);
    Trie<> trie;
    for (auto& word : words) {
        std::cin >> word;
        trie.insert(word);
    }

    for (const auto& word : words) {
        // 自分以外にも同じ接頭辞を持つ単語があれば、その頂点を 2 語以上が通る。
        int v = 0, len = 0;
        for (char ch : word) {
            v = trie.nodes[v].next[ch - 'a'];
            if (trie.nodes[v].subtree_count < 2) break;
            ++len;
        }
        std::cout << len << '\n';
    }
}
