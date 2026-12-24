#include "algorithm/inverse_permutation.hpp"

#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> p(n), target(m);
    std::iota(p.begin(), p.end(), 0);
    for (int i = 0; i < m; ++i) {
        int a;
        std::cin >> a;
        --a;
        // 交換を省くと、以降はこの 2 個のラベルが通常の操作と入れ替わる。
        // ラベル 0 が関わるときだけ、相手の最終位置が答えになる。
        if (p[a] == 0) target[i] = p[a + 1];
        if (p[a + 1] == 0) target[i] = p[a];
        std::swap(p[a], p[a + 1]);
    }
    auto final_pos = inverse_permutation(p);
    for (int x : target) std::cout << final_pos[x] + 1 << '\n';
}
