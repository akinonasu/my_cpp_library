#include "math/matrix.hpp"
#include "math/modint.hpp"
#include "string/aho_corasick.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n;
    int m;
    std::cin >> n >> m;
    std::vector<std::string> banned(m);
    for (auto& s : banned) std::cin >> s;

    // 禁止語は a, b のみで長さ 6 以下なので、根を含めて高々 127 状態。
    AhoCorasick<2> ac(banned);
    int k = ac.state_count();
    Matrix<mint> trans(k, k);
    for (int v = 0; v < k; ++v) {
        for (char c : {'a', 'b'}) {
            int u = ac.next(v, c);
            // 末尾に禁止語が現れる遷移を除き、状態 v から u に移る文字数を数える。
            if (ac.match_count(u) == 0) ++trans[v][u];
        }
    }

    // 初期状態は 0。n 文字後の行き先すべてについて通り数を足す。
    auto ways = trans.pow(n);
    mint ans = 0;
    for (mint count : ways[0]) ans += count;
    std::cout << ans << '\n';
}
