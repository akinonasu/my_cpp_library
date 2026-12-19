#include "math/modint.hpp"
#include "math/polynomial/interpolate_consecutive.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;

    // 差分が i^k なので、累積和は次数 k+1 の多項式。0 から k+1 までの値で補間できる。
    const int last = std::min(n, k + 1);
    std::vector<mint1000000007> sums(last + 1);
    for (int i = 1; i <= last; ++i)
        sums[i] = sums[i - 1] + mint1000000007(i).pow(k);
    std::cout << (n == last ? sums[n] : interpolate_consecutive(sums, n)) << '\n';
}
