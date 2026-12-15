#include "algorithm/cumulative_sum_2D.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<int>> a(n, std::vector<int>(n));
    for (auto& row : a) {
        for (int& x : row) std::cin >> x;
    }

    // 中央値は高い方から k²/2 + 1 番目。x より高いマスが k²/2 個以下なら中央値は x 以下。
    auto possible = [&](int x) {
        CumulativeSum2D<int> high(n, n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) high.set(i, j, a[i][j] > x);
        }
        high.build();
        for (int i = 0; i + k <= n; ++i) {
            for (int j = 0; j + k <= n; ++j) {
                if (high.sum(i, j, i + k, j + k) <= k * k / 2) return true;
            }
        }
        return false;
    };

    int ng = -1, ok = 1'000'000'000;
    while (ok - ng > 1) {
        int mid = std::midpoint(ng, ok);
        (possible(mid) ? ok : ng) = mid;
    }
    std::cout << ok << '\n';
}
