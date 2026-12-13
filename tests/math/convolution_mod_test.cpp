#include "math/convolution/convolution_mod.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

template <class T>
void check(const std::vector<T>& a, const std::vector<T>& b, int mod) {
    int n = int(a.size()), m = int(b.size());
    std::vector<int> expected(n && m ? n + m - 1 : 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            int r = int((__int128_t(a[i]) * b[j] + expected[i + j]) % mod);
            expected[i + j] = r < 0 ? r + mod : r;
        }
    assert(convolution_mod(a, b, mod) == expected);
}

int main() {
    constexpr int lim = std::numeric_limits<int>::max();
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check<int>({}, {}, 1);
    check<int>({}, {1}, 12);
    check<int>({1}, {}, 12);
    check<long>({lo, hi}, {lo, hi}, lim);
    check<int>({1, -2, 3}, {4, 5}, 12);
    assert((convolution_mod({-1}, {2}) == std::vector<int>{1'000'000'005}));

    std::mt19937_64 rng(931741);
    std::uniform_int_distribution<long> value(lo, hi);
    for (int mod : {1, 2, 12, 167772161, 469762049, 754974721, 998244353, 1'000'000'007, lim - 1, lim}) {
        for (int n : {1, 32, 33, 64, 65, 257}) {
            check(std::vector<int>(n, mod - 1), std::vector<int>(65, -1), mod);
            check(std::vector<long>(n, lo), std::vector<long>(65, hi), mod);
        }
    }
    for (int rep = 0; rep < 500; ++rep) {
        std::vector<long> a(rng() % 121), b(rng() % 121);
        for (long& x : a) x = value(rng);
        for (long& x : b) x = value(rng);
        check(a, b, int(rng() % lim) + 1);
    }
}
