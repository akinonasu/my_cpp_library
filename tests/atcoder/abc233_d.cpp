#include "algorithm/zero_sum_ranges.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 最短長は既定で 1 なので、K = 0 でも空区間は数えない。
    std::cout << count_subarray_sum(a, k) << '\n';
}
