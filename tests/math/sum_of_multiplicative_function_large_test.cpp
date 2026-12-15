#include "math/sum_of_multiplicative_function_large.hpp"

#include <cassert>
#include <random>
#include "math/modint.hpp"
#include "math/sum_of_multiplicative_function.hpp"

int main() {
    using Mint = StaticModInt<469762049>;
    std::mt19937 rng(20261215);
    for (int n = 0; n <= 500; ++n) {
        Mint a = rng(), b = rng(), expected = 0;
        auto power = [&](int p, int e) { return a * e + b * p; };
        // 各整数を独立に試し割りする。
        for (int i = 1; i <= n; ++i) {
            int x = i;
            Mint y = 1;
            for (int p = 2; p * p <= x; ++p) {
                if (x % p) continue;
                int e = 0;
                while (x % p == 0) {
                    x /= p;
                    ++e;
                }
                y *= power(p, e);
            }
            if (x > 1) y *= power(x, 1);
            expected += y;
        }
        assert(sum_of_multiplicative_function_large(n, a, b, power) == expected);
    }
    // 処理の切り替わる 8^6, 12^6 と商の境界の前後。2 が可逆でない法でも比較する。
    using R = StaticModInt<12>;
    auto f = [](int p, int e) {
        assert(e >= 2);
        return R(p) + e * e;
    };
    for (int s : {511, 512, 1728, 4096}) {
        for (int delta : {-1, 0, 1}) {
            for (int n : {s * s + delta, s * (s + 1) + delta}) {
                assert(sum_of_multiplicative_function_large(n, R(-1), R(5), f) == sum_of_multiplicative_function(n, R(-1), R(5), f));
                // 素数で 0 でも平方数では 1 となる関数。
                auto square = [](int, int e) { return long(e % 2 == 0); };
                assert(sum_of_multiplicative_function_large(n, 0L, 0L, square) == (n < s * s ? s - 1 : s));
            }
        }
    }
    // 約数の個数の総和を、積が n 以下の正整数の組を数えて検算する。
    constexpr long n = 100'000'000;
    long expected = -n;
    for (int i = 1; i <= 10'000; ++i) expected += 2 * (n / i);
    assert(sum_of_multiplicative_function_large(n, 2L, 0L, [](int, int e) { return e + 1; }) == expected);
}
