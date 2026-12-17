#include "algorithm/max_spaced_sum_by_size.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

// 先頭から 1 個ずつ見て、選ぶ / 選ばないを両方試す。
void check(const std::vector<long>& a, int gap) {
    int n = int(a.size());
    std::vector<long> expected(1, 0);
    auto visit = [&](auto& self, int i, int k, long sum) -> void {
        if (i >= n) {
            if (k == int(expected.size())) expected.push_back(LONG_MIN);
            expected[k] = std::max(expected[k], sum);
            return;
        }
        self(self, i + 1, k, sum);
        self(self, i + gap, k + 1, sum + a[i]);
    };
    visit(visit, 0, 0, 0);
    assert(max_spaced_sum_by_size(a, gap) == expected);
}

int main() {
    assert((max_spaced_sum_by_size({}, 1) == std::vector<long>{0}));
    assert((max_spaced_sum_by_size({-9, -4, -7}, INT_MAX) == std::vector<long>{0, -4}));
    check({LONG_MAX, -LONG_MAX}, 1);
    check({-LONG_MAX, 0, -LONG_MAX, 0, 0, 0, 0, 0, 0, 0}, 3);
    std::mt19937 rng(383);
    for (int n = 1; n <= 13; ++n) {
        for (int t = 0; t < 40; ++t) {
            std::vector<long> a(n);
            for (long& x : a) x = (long(rng() % 11) - 5) * 1000000000L;
            for (int gap = 1; gap <= n + 1; ++gap) check(a, gap);
        }
    }

    // 個数 DP と分割統治の切替前後。端数ブロックも含めて、後ろからの DP と全個数を比較する。
    for (int gap = 1; gap <= 8; ++gap) {
        for (int tail = 0; tail <= gap + 1; ++tail) {
            int n = gap * gap * gap + tail;
            std::vector<long> a(n);
            for (long& x : a) x = int(rng() % 201) - 100;
            int m = (n - 1) / gap + 1;
            std::vector dp(n + gap, std::vector<long>(m + 1, LONG_MIN));
            for (auto& row : dp) row[0] = 0;
            for (int i = n - 1; i >= 0; --i) {
                for (int k = 1; i + (k - 1) * gap < n; ++k)
                    dp[i][k] = std::max(dp[i + 1][k], a[i] + dp[i + gap][k - 1]);
            }
            auto ans = max_spaced_sum_by_size(a, gap);
            assert(ans == dp[0]);
            for (int k = 1; k < m; ++k) assert(ans[k] - ans[k - 1] >= ans[k + 1] - ans[k]);
        }
    }
}
