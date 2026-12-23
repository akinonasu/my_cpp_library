#include "data_structure/unionfind/unionfind.hpp"
#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::string s;
    std::cin >> n >> m >> s;
    UnionFind uf(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        uf.merge(a - 1, b - 1);
    }

    Combination<mint> comb(n + 1);
    mint ans = 1;
    bool can_flip_parity = false;
    for (const auto& group : uf.groups()) {
        std::vector<int> counts(26);
        for (int v : group) {
            if (++counts[s[v] - 'a'] >= 2) can_flip_parity = true;
        }
        // 各連結成分内で自由に並べ替えられる。同じ文字は区別しない。
        ans *= comb.multinomial(counts);
    }

    // 同一成分に同じ文字があれば、その2文字の交換で見た目を変えずに偶奇を反転できる。
    // なければ文字列と置換は一対一で、全置換のうち偶置換（半数）だけが候補となる。
    // 経路上の交換で任意の2点を O(N) 回で交換でき、全体でも O(N^2) 回 < 10^100。
    // M >= 1 なので余った偶数回の操作は同じ辺を2回ずつ交換して埋められる。
    if (!can_flip_parity) ans /= 2;
    std::cout << ans << '\n';
}
