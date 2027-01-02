#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    auto dist_sum = [](int len) {
        mint1000000007 sum = 0;
        for (int i = 0; i < len; ++i) {
            long x;
            std::cin >> x;
            // 座標を右端にする組は i 個、左端にする組は len-1-i 個。
            sum += mint1000000007(x) * (2 * i + 1 - len);
        }
        return sum;
    };
    auto sx = dist_sum(n);
    auto sy = dist_sum(m);
    // 長方形の総面積は、横幅の総和と縦幅の総和の積。
    std::cout << (sx * sy).val() << '\n';
}
