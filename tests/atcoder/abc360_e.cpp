#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    int n, k;
    std::cin >> n >> k;

    // 異なる 2 位置の交換確率は 2/n²。黒が先頭にあるかどうかの 2 状態にまとめる。
    mint swap_pair = mint(2) / (mint(n) * n);
    mint leave = (n - 1) * swap_pair;
    Matrix<mint> trans{{1 - leave, swap_pair}, {leave, 1 - swap_pair}};

    // 初期状態は (1, 0)。先頭以外の各位置に黒がある確率は対称性から等しい。
    auto prob = trans.pow(k);
    std::cout << prob[0][0] + prob[1][0] * (n + 2) / 2 << '\n';
}
