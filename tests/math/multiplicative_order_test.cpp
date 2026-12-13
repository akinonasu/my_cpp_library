#include "math/modular/multiplicative_order.hpp"
#include <cassert>
#include <climits>
#include <cstdint>

int main() {
    // 余りが初めて 1 mod m に戻る時刻を直接調べる。
    for (int m = 1; m <= 200; ++m) {
        for (int a = 0; a < m; ++a) {
            int want = -1, v = 1 % m;
            for (int k = 1; k <= m; ++k) {
                v = v * a % m;
                if (v == 1 % m) {
                    want = k;
                    break;
                }
            }
            assert(multiplicative_order(a, m) == want);
            assert(multiplicative_order(a - m, m) == want);
        }
    }
    assert(multiplicative_order(LONG_MIN, 1) == 1);
    assert(multiplicative_order(LONG_MIN, LONG_MAX) == 2);
    assert(multiplicative_order(LONG_MIN, 1L << 62) == -1);
    assert(multiplicative_order(2, LONG_MAX) == 63);
    assert(multiplicative_order(5, 1L << 62) == (1L << 60));
    assert(multiplicative_order(3, 998244353) == 998244352);

    // 大きな奇数の法でも、桁あふれしない逐次累乗で位数を確認する。
    constexpr long m = (1L << 61) - 1;
    long a = 1;
    for (int i = 1; i <= 61; ++i) {
        a = long(__int128_t(a) * 2 % m);
        assert(multiplicative_order(a, m) == (i == 61 ? 1 : 61));
    }
}
