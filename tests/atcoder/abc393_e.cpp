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
    // 条件を満たす d 自身を置き、各 x の約数の最大値を求める。
    std::vector<int> best(m);
    for (int d = 1; d <= m; ++d) {
        if (count[d - 1] >= k) best[d - 1] = d;
    }
    divisor_fold<monoid::Max<int>>(best);
    for (int x : a) std::cout << best[x - 1] << '\n';
}
