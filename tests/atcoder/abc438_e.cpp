#include "algorithm/doubling.hpp"

#include <functional>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    Doubling water(n, 1'000'000'000L, std::plus<long>{}, 0L);
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        // 渡す前に水を入れるので、辺の重みは移動元の人の番号。
        water.set_next(i, a - 1, i + 1);
    }
    water.build();

    while (q--) {
        int t, b;
        std::cin >> t >> b;
        std::cout << water.jump(b - 1, t).val << '\n';
    }
}
