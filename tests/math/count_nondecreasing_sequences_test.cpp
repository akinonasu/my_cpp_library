#include "math/count_nondecreasing_sequences.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

int main() {
    assert(count_nondecreasing_sequences({}, {}) == 1);
    assert(count_nondecreasing_sequences({0}, {0}) == 0);
    assert(count_nondecreasing_sequences({-1, -2}, {0, 1}) == 2);
    assert(count_nondecreasing_sequences({3, 0}, {4, 3}) == 0);
    constexpr int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    assert(count_nondecreasing_sequences({low, low}, {high, low + 3}) == 6);
    assert(count_nondecreasing_sequences({high - 3, low}, {high, high}) == 6);

    std::mt19937 gen(247);
    for (int trial = 0; trial < 1500; ++trial) {
        int n = gen() % 8;
        std::vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(gen() % 5) - 2;
            b[i] = a[i] + int(gen() % 5) + 1;
        }
        auto brute = [&](this auto&& self, int i, int last) -> int {
            if (i == n) return 1;
            int sum = 0;
            for (int x = std::max(a[i], last); x < b[i]; ++x) sum += self(i + 1, x);
            return sum;
        };
        assert(count_nondecreasing_sequences(a, b) == brute(0, -2));
    }

    // 大きい正方形の畳み込みと端の切れた正方形を、末尾がちょうど j の列を数える DP と照合する。
    for (int m : {1, 511, 512, 513, 1024, 1711, 2048, 4097}) {
        int n = m > 2048 ? 4175 : 1763;
        int width = m > 2048 ? 2200 : 800;
        std::vector<int> a(n), b(n);
        std::vector<mint> dp(m);
        dp[0] = 1;
        for (int i = 0; i < n; ++i) {
            a[i] = std::max(0, i * m / n - width - int(gen() % 20));
            b[i] = std::min(m, i * m / n + width + int(gen() % 20));
            mint sum = 0;
            for (int j = 0; j < m; ++j) {
                sum += dp[j];
                dp[j] = a[i] <= j && j < b[i] ? sum : 0;
            }
        }
        mint expected = 0;
        for (auto x : dp) expected += x;
        assert(count_nondecreasing_sequences(a, b) == expected);
    }
}
