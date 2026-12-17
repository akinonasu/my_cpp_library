#include "string/trie.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k, q;
    std::string t;
    std::cin >> n >> m >> k >> t;
    std::vector<std::string> scores(n);
    for (auto& s : scores) {
        std::cin >> s;
        // 正解を 0、不正解を 1 にすると、辞書順で小さい人ほど優先される。
        for (int j = 0; j < k; ++j) s[j] = s[j] == t[j] ? '0' : '1';
    }
    std::cin >> q;
    Trie<2, '0'> trie;
    trie.reserve(1 + (n + q + 1) * k);
    for (const auto& s : scores) trie.insert(s);
    // 全問不正解を末尾の番兵にすると、M = N でも全問不正解の人だけが落ちる。
    trie.insert(std::string(k, '1'));

    while (q--) {
        int i, j;
        std::cin >> i >> j;
        auto& s = scores[i - 1];
        trie.erase(s);
        s[j - 1] = s[j - 1] == '0' ? '1' : '0';
        trie.insert(s);
        // 同点の全員が枠に収まるのは、M + 1 番目（0 始まりで M）より真に小さいとき。
        bool pass = s < *trie.kth_element(m);
        std::cout << (pass ? "Yes" : "No") << '\n';
    }
}
