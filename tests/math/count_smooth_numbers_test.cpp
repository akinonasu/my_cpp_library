#include "math/count_smooth_numbers.hpp"

#include <cassert>
#include <limits>
#include <vector>

int main() {
    // 試し割りで各数の最大素因数を求め、合成数を含む全ての p で比較する。
    constexpr int limit = 100'000;
    std::vector<int> largest(limit + 1);
    for (int x = 2; x <= limit; ++x) {
        int y = x;
        for (int d = 2; d * d <= y; ++d) {
            while (y % d == 0) {
                largest[x] = d;
                y /= d;
            }
        }
        if (y > 1) largest[x] = y;
    }
    for (int p = 0; p <= 100; ++p) {
        assert(count_smooth_numbers(0, p) == 0);
        int count = 0;
        for (int n = 1; n <= limit; ++n) {
            count += largest[n] <= p;
            if (n <= 100 || n % 1000 == 0) assert(count_smooth_numbers(n, p) == count);
        }
    }

    // 素数べきの境界、64 bit を超える途中積、32 bit を超える答え。
    constexpr long mx = std::numeric_limits<long>::max();
    assert(count_smooth_numbers(mx, 1) == 1);
    assert(count_smooth_numbers((1L << 62) - 1, 2) == 62);
    assert(count_smooth_numbers(1L << 62, 2) == 63);
    assert(count_smooth_numbers(mx, 2) == 63);
    long expected = 0;
    for (long a = mx; a > 0; a /= 2)
        for (long b = a; b > 0; b /= 3) ++expected;
    assert(count_smooth_numbers(mx, 3) == expected);
    assert(count_smooth_numbers(10'000'000'000'000'000L, 97) == 2'345'134'674L);
}
