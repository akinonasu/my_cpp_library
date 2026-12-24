#include "math/convolution/bitwise_convolution.hpp"
#include "math/geometric_power_sum.hpp"
#include "math/modint.hpp"

#include <bit>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<mint> f(1);
    for (int i = 0; i < k; ++i) {
        int a;
        std::cin >> a;
        if (a >= int(f.size())) f.resize(std::bit_ceil(unsigned(a + 1)));
        ++f[a];
    }

    // Nim で先手が勝つのは XOR が 0 でないとき。m 個の山は f の m 回の XOR 畳み込み。
    // XOR 変換後なら普通のべき乗なので、1～n 回分を等比和でまとめる。
    xor_transform(f);
    for (auto& v : f) v *= geometric_power_sum(v, n).second;
    xor_transform(f, true);

    std::cout << std::accumulate(f.begin() + 1, f.end(), mint(0)) << '\n';
}
