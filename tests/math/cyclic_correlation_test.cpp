#include "math/convolution/cyclic_correlation.hpp"
#include "math/modint.hpp"
#include "math/modint_fast.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

void check(const std::vector<long>& a, const std::vector<long>& b) {
    // 定義どおり a を左シフトして全ての内積を求める。
    int n = int(a.size());
    std::vector<mint> expected(n);
    for (int s = 0; s < n; ++s)
        for (int i = 0; i < n; ++i) expected[s] += mint(a[(i + s) % n]) * b[i];

    std::vector<mint> x(a.begin(), a.end()), y(b.begin(), b.end());
    assert(cyclic_correlation(x, y) == expected);
    auto fast = cyclic_correlation<fps_mint>({a.begin(), a.end()}, {b.begin(), b.end()});
    auto result = cyclic_correlation(a, b);
    assert(int(fast.size()) == n && int(result.size()) == n);
    for (int s = 0; s < n; ++s) {
        assert(fast[s].val() == expected[s].val());
        assert(result[s] == long(expected[s].val()));
    }
}

int main() {
    assert(cyclic_correlation({}, {}).empty());
    assert(cyclic_correlation({-1}, {1}) == std::vector<int>{998244352});
    assert((cyclic_correlation({1, 2, 3}, {0, 1, 0}) == std::vector<int>{2, 3, 1}));
    assert((cyclic_correlation({-1, -1}, {1, 1}) == std::vector<int>{998244351, 998244351}));
    check({}, {});
    check({LONG_MIN}, {LONG_MAX});
    check({LONG_MAX, 0, LONG_MIN}, {-1, LONG_MIN, LONG_MAX});

    std::mt19937 rng(291);
    for (int n : {1, 2, 3, 17, 31, 32, 33, 63, 64, 65, 127, 128, 129}) {
        for (int rep = 0; rep < 20; ++rep) {
            std::vector<long> a(n), b(n);
            for (long& x : a) x = long(rng()) - (1L << 31);
            for (long& x : b) x = long(rng()) - (1L << 31);
            check(a, b);
        }
    }
}
