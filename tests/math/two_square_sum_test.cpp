#include "math/two_square_sum.hpp"

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

int main() {
    // 座標を直接走査し、0、軸上、対角線上を含めて順序対を全比較する。
    constexpr int limit = 20000;
    std::vector<std::vector<std::pair<long, long>>> expected(limit + 1);
    for (int x = 0; x * x <= limit; ++x)
        for (int y = 0; x * x + y * y <= limit; ++y)
            expected[x * x + y * y].emplace_back(x, y);
    for (int n = 0; n <= limit; ++n) {
        auto ans = two_square_sum(n);
        std::sort(ans.begin(), ans.end());
        assert(ans == expected[n]);
    }

    // 大きい入力では既知の素因数から求めた解の個数と、各解の妥当性・一意性を確認。
    auto check = [](long n, int count) {
        auto ans = two_square_sum(n);
        assert(int(ans.size()) == count);
        std::sort(ans.begin(), ans.end());
        assert(std::adjacent_find(ans.begin(), ans.end()) == ans.end());
        for (auto [x, y] : ans) {
            assert(0 <= x && x <= 1'000'000'000 && 0 <= y && y <= 1'000'000'000);
            assert(x * x + y * y == n);
        }
    };
    check(1L << 59, 1);
    check(3L << 58, 0);
    check(999'999'999'999'999'989L, 2);
    check(998244353L * 469762049, 4);
    check(998244353L * 998244353, 4);
    check(1'000'000'000'000'000'000L, 20);
    check(125L * 169 * 17 * 29 * 37 * 41 * 53 * 61 * 73 * 89, 4 * 3 * 256);
}
