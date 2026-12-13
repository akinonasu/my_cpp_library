#include "math/modular/discrete_log.hpp"
#include <cassert>
#include <climits>
#include <numeric>
#include <vector>

int main() {
    // 累乗列が初めて重複するまで、各剰余への初到達時刻を記録する。
    for (int m = 1; m <= 100; ++m) {
        for (int a = 0; a < m; ++a) {
            std::vector<int> first(m, -1);
            int x = 0;
            for (int v = 1 % m; first[v] == -1; v = v * a % m) first[v] = x++;
            for (int b = 0; b < m; ++b) {
                assert(discrete_log(a, b, m) == first[b]);
                assert(discrete_log(a - m, b - 2 * m, m) == first[b]);
            }
        }
    }
    assert(discrete_log(0, 0, 1) == 0);
    assert(discrete_log(0, 1, 7) == 0);
    assert(discrete_log(0, 0, 7) == 1);
    assert(discrete_log(2, 0, 1L << 62) == 62);
    assert(discrete_log(2, 0, 12) == -1);
    assert(discrete_log(2, 8, 12) == 3);
    assert(discrete_log(LONG_MIN, LONG_MIN, LONG_MAX) == 1);
    assert(discrete_log(LONG_MIN, 2, LONG_MAX) == -1);
    assert(discrete_log(LONG_MAX, LONG_MIN, INT_MAX) == -1);

    // 法 2^31-1 の原始根 7。逆元までの最短指数は p-2。
    constexpr long p = INT_MAX;
    auto pow_mod = [](long a, long x, long m) {
        long res = 1;
        for (; x; x >>= 1) {
            if (x & 1) res = long(__int128_t(res) * a % m);
            a = long(__int128_t(a) * a % m);
        }
        return res;
    };
    for (long q : {2, 3, 7, 11, 31, 151, 331}) assert(pow_mod(7, (p - 1) / q, p) != 1);
    for (long x : {65535L, 65536L, 65537L, p - 2})
        assert(discrete_log(7, pow_mod(7, x, p), p) == x);
    // 5 の法 2^34 での位数は 2^32。積も答えも 32 bit に収まらない。
    constexpr long m = 1L << 34, x = (1L << 32) - 1;
    assert(discrete_log(5, pow_mod(5, x, m), m) == x);
}
