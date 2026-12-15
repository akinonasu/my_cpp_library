#include "data_structure/unionfind/unionfind.hpp"
#include "string/kmp.hpp"

#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    int n = int(s.size()), m = int(t.size());
    // 周期列の先頭 n 箇所で t が始まるかを調べるには、末尾を m - 1 文字だけ延ばせばよい。
    std::string text = s;
    for (int i = 0; i < m - 1; ++i) text += s[i % n];

    UnionFind uf(n);
    int ans = 0;
    for (int i : kmp_search(text, t)) {
        // 一致位置から m 進む辺を張る。入次数・出次数は高々 1 なので、各成分はパスか閉路。
        if (!uf.merge(i, (i + m) % n)) {
            std::cout << -1 << '\n';
            return 0;
        }
        // パスの辺数が連続して読める t の個数。
        ans = std::max(ans, uf.size(i) - 1);
    }
    std::cout << ans << '\n';
}
