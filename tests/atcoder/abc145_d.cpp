#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    int x, y;
    std::cin >> x >> y;

    // 1 手で座標の和が 3 増える。全 n 手のうち (2, 1) を選ぶのは x - n 回。
    if ((x + y) % 3 != 0) {
        std::cout << 0 << '\n';
        return 0;
    }
    int n = (x + y) / 3;
    Combination<mint1000000007> comb;
    // 回数が負または n を超えるときも C が 0 を返す。
    std::cout << comb.C(n, x - n) << '\n';
}
