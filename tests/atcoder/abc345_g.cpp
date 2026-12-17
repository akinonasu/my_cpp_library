#include "math/modint.hpp"
#include "math/polynomial/fps_power_projection.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> dice(k + 1, int(mint(k).inv().val()));
    dice[0] = 0;

    // i 回振った後の未到達確率は dice(x)^i の 0 次から n-1 次までの係数和。
    // 全係数が 1 の多項式を掛け、n-1 次の係数だけを全ての i について取り出す。
    auto stay = fps_power_projection(dice, std::vector<int>(n, 1), n - 1);
    stay.push_back(0);  // 1 回につき必ず 1 以上進むため、n 回後は全員ゴールしている。
    for (int i = 1; i <= n; ++i) std::cout << mint(stay[i - 1]) - stay[i] << '\n';
}
