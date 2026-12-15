#include "math/convolution/divisor_convolution.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 正整数 d の情報は添字 d - 1 に置く。変換後は d の倍数の出現回数になる。
    int m = *std::max_element(a.begin(), a.end());
    std::vector<int> count(m);
    for (int x : a) ++count[x - 1];
    multiple_zeta_transform(count);

    // d の倍数が k 個以上あれば、指定された倍数を含めて k 個選べる。
    // d を昇順に試して上書きすると、各 x に対して条件を満たす最大の約数が残る。
    std::vector<int> best(m + 1);
    for (int d = 1; d <= m; ++d) {
        if (count[d - 1] < k) continue;
        for (int x = d; x <= m; x += d) best[x] = d;
    }
    for (int x : a) std::cout << best[x] << '\n';
}
