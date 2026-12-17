#include "algorithm/max_spaced_sum_by_size.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<long> prefix(n + 1);
    for (int i = 0; i < n; ++i) {
        std::cin >> prefix[i + 1];
        prefix[i + 1] += prefix[i];
    }
    // 長さ k のタイルを左端の位置で表す。重ならない条件は左端どうしの距離が k 以上。
    std::vector<long> weights(n - k + 1);
    for (int i = 0; i + k <= n; ++i) weights[i] = prefix[i + k] - prefix[i];
    auto ans = max_spaced_sum_by_size(weights, k);
    for (int i = 1; i <= n / k; ++i) std::cout << ans[i] << (i == n / k ? '\n' : ' ');
}
