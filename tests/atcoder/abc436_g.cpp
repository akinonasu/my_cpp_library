#include "math/count_unbounded_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    long m;
    std::cin >> n >> m;

    std::vector<int> weights(n);
    for (int& a : weights) std::cin >> a;

    // 余り M - Σ A_i x_i を重み 1 の変数にすれば、和が M に等しい場合を数えればよい。
    weights.push_back(1);
    std::cout << count_unbounded_sum(weights, m) << '\n';
}
