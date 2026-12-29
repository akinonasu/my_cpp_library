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
    for (auto& word : words) std::cin >> word;
    Trie<> trie(words);

    // 自分も登録済みなので、2 語以上が共有する接頭辞を探す。
    for (const auto& word : words) std::cout << trie.longest_prefix_length(word, 2) << '\n';
}
