#include "algorithm/inversion_num.hpp"
#include "data_structure/fenwick_tree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> p(n);
    for (int& x : p) {
        std::cin >> x;
        --x;
    }

    // 窓内の転倒数を、各値の出現個数を持つ Fenwick 木で更新する。
    FenwickTree<int> bit(n);
    long inv = 0;
    for (int i = 0; i < k; ++i) {
        inv += i - bit.sum(p[i] + 1);
        bit.add(p[i], 1);
    }
    long total = inv;
    for (int i = k; i < n; ++i) {
        inv -= bit.sum(p[i - k]);
        bit.add(p[i - k], -1);
        inv += k - 1 - bit.sum(p[i] + 1);
        bit.add(p[i], 1);
        total += inv;
    }

    // 窓外が関わる転倒数の合計は変わらない。
    // 窓内の転倒数の期待値は K(K-1)/4 なので、その増減を全窓で平均する。
    mint ans = mint(inversion_number(p)) - mint(total) / (n - k + 1) + mint(k) * (k - 1) / 4;
    std::cout << ans << '\n';
}
