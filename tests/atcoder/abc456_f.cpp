#include "data_structure/min_plus_matrix.hpp"
#include "data_structure/swag.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::vector<long> a(n);
        for (long& x : a) std::cin >> x;

        using M = monoid::MinPlusMatrix<2>;
        MonoidAggregateDeque<M> window;
        long answer = M::inf;
        for (int r = 0; r < n; ++r) {
            // 状態 0 は払わない、1 は払う。無料で埋められるのは 1 日の穴だけ。
            M step;
            step[0][1] = step[1][1] = a[r];
            step[1][0] = 0;
            window.push_back(step);
            if (window.size() < k) continue;

            // r に払って終わる K 連休。左端 l で払うか、前日から連休を始める。
            int l = r - k + 1;
            auto dp = window.prod().apply({0, l == 0 ? M::inf : a[l - 1]});
            answer = std::min(answer, dp[1]);
            window.pop_front();
        }
        std::cout << answer << '\n';
    }
}
