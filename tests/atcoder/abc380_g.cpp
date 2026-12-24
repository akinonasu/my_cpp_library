#include "algorithm/inversion_num.hpp"
#include "algorithm/inversion_window.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> p(n);
    for (int& x : p) std::cin >> x;

    InversionWindow window(p);
    long total = 0;
    for (int l = 0; l <= n - k; ++l) total += window.move_to(l, l + k);

    // 窓外が関わる転倒数の合計は変わらない。
    // 窓内の転倒数の期待値は K(K-1)/4 なので、その増減を全窓で平均する。
    mint ans = mint(inversion_number(p)) - mint(total) / (n - k + 1) + mint(k) * (k - 1) / 4;
    std::cout << ans << '\n';
}
