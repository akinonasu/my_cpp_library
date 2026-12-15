#include "string/trie.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    Trie<> trie;
    constexpr int inf = std::numeric_limits<int>::max() / 4;
    std::vector<int> min_tail;
    while (n--) {
        std::string s;
        std::cin >> s;
        trie.insert(s);
        min_tail.resize(trie.node_count(), inf);

        int v = 0, ans = int(s.size());  // 全て削除して空文字列にする場合。
        for (int i = 0; i < int(s.size()); ++i) {
            v = trie.nodes[v].next[s[i] - 'a'];
            // 接頭辞をここまで残す。残りを削除し、過去の単語の最短の末尾を足す。
            int tail = int(s.size()) - i - 1;
            ans = std::min(ans, tail + min_tail[v]);
            min_tail[v] = std::min(min_tail[v], tail);  // 自分自身は比較後に登録。
        }
        std::cout << ans << '\n';
    }
}
