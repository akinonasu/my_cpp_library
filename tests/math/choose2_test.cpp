#include "math/choose2.hpp"

#include <cassert>
#include <climits>
#include <initializer_list>
#include <random>
#include <type_traits>

static_assert(std::is_same_v<decltype(choose2(0)), long>);
static_assert(choose2(0) == 0 && choose2(1) == 0 && choose2(2) == 1);
static_assert(choose2(5) == 10);
static_assert(choose2(100'000) == 4'999'950'000L);
static_assert(choose2(2'000'000'000L) == 1'999'999'999'000'000'000L);
static_assert(choose2(1L << 32) == 9'223'372'034'707'292'160L);

int main() {
    // n 個の要素に新しい 1 個を加えると、新しいペアは n 組増える。
    long expected = 0;
    for (int n = 0; n <= 1'000'000; ++n) {
        assert(choose2(n) == expected);
        expected += n;
    }

    // 積を作る前に偶数側を 2 で割る独立な式と、long の上限付近で比較する。
    auto expected_pairs = [](long n) {
        if (n % 2 == 0) return (n / 2) * (n - 1);
        return n * ((n - 1) / 2);
    };
    for (long n : {long(INT_MAX), long(INT_MAX) + 1, (1L << 32) - 1, 1L << 32}) {
        assert(choose2(n) == expected_pairs(n));
    }
    std::mt19937_64 rng(231221);
    for (int i = 0; i < 100'000; ++i) {
        long n = long(rng() % ((1UL << 32) + 1));
        assert(choose2(n) == expected_pairs(n));
    }
}
