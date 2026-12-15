#include "algorithm/inversion_num.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 区間 [l, r) の平均が x 未満 ⇔ a[i] - x の累積和で sum[l] > sum[r]。
    // そのような区間が k 個未満となる最大の整数 x が答え。
    std::vector<long> sum(n + 1);
    int ok = 1, ng = 1'000'000'001;
    while (ng - ok > 1) {
        int x = std::midpoint(ok, ng);
        for (int i = 0; i < n; ++i) sum[i + 1] = sum[i] + a[i] - x;
        (inversion_number(sum) < k ? ok : ng) = x;
    }
    std::cout << ok << '\n';
}
