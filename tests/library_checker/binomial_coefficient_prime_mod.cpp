#include "math/combination.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, m;
    std::cin >> t >> m;
    // 素数 m を先に設定する。n < m なので階乗表を必要に応じて拡張できる。
    dmint::set_mod(m);
    Combination<dmint> comb;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << comb.C(n, k) << '\n';
    }
}
