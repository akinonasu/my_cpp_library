#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    Combination<mint> comb;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        // A の順位を固定。上位 k 人が x 人重なるように B の上位集合を選ぶ。
        int rest = n - 2 * k;
        mint sum = 0;
        for (int x = 1; x <= k; ++x) {
            mint ways = comb.C(k, x) * comb.C(n - k, k - x);
            // どちらの上位にも入らない rest + x 人から、方式②が補充する x 人は確定済み。
            // 方式①はここから一様に x 人を補充するので、方式①だけの人数の期待値は x * rest / (rest + x)。
            sum += ways * x * rest * comb.inv(rest + x);
        }
        // A の全順位と、B の上位・下位それぞれの並べ方を掛ける。
        std::cout << sum * comb.fact(n) * comb.fact(k) * comb.fact(n - k) << '\n';
    }
}
