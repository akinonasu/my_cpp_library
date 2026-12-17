#include "algorithm/max_disjoint_subarray_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    long base = 0;
    std::vector<long> gain(n);
    for (int i = 0; i < n; ++i) {
        long a, b;
        std::cin >> a >> b;
        base += a;
        gain[i] = b - a;
    }
    // 1 回の反転で変わる境界は両端だけ。最後に裏向きの部分は高々 k 区間で、各区間を 1 回ずつ反転すれば作れる。
    std::cout << base + max_disjoint_subarray_sum(gain, k) << '\n';
}
