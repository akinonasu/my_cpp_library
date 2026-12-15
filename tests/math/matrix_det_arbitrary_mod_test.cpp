#include "math/matrix_det_arbitrary_mod.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

// 順列展開で独立に確認する。途中の積は毎回 mod を取って long の範囲に収める。
int brute(const std::vector<std::vector<long>>& a, int mod) {
    int n = int(a.size());
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    long ans = 0;
    do {
        long t = 1;
        for (int i = 0; i < n; ++i) {
            t = t * (a[i][p[i]] % mod) % mod;
            for (int j = 0; j < i; ++j)
                if (p[j] > p[i]) t = -t;
        }
        ans = (ans + t) % mod;
    } while (std::next_permutation(p.begin(), p.end()));
    return int(ans < 0 ? ans + mod : ans);
}

int main() {
    using Rows = std::vector<std::vector<int>>;
    constexpr int m = std::numeric_limits<int>::max();
    assert(matrix_det_arbitrary_mod(Rows{}, 1) == 0);
    assert(matrix_det_arbitrary_mod(Rows{}, 6) == 1);
    assert(matrix_det_arbitrary_mod(Rows{{-1}}, 6) == 5);
    assert(matrix_det_arbitrary_mod(Rows{{0, 1}, {1, 0}}, 6) == 5);
    assert(matrix_det_arbitrary_mod(Rows{{2, 3}, {3, 2}}, 6) == 1);
    assert(matrix_det_arbitrary_mod(Rows{{2, 0}, {0, 3}}, 6) == 0);
    assert(matrix_det_arbitrary_mod(Rows{{0, 1}, {0, 2}}, 6) == 0);
    assert(matrix_det_arbitrary_mod(Rows{{1, m - 1}, {m - 1, 0}}, m) == m - 1);

    std::mt19937_64 rng(507);
    for (int mod : {1, 2, 4, 6, 9, 12, 60, 998244353, 1'000'000'000, m - 1, m}) {
        for (int n = 1; n <= 6; ++n) {
            for (int trial = 0; trial < 32; ++trial) {
                std::vector<std::vector<long>> a(n, std::vector<long>(n));
                for (auto& row : a)
                    for (long& x : row) x = long(rng());
                a[0][0] = std::numeric_limits<long>::min();
                a[n - 1][n - 1] = std::numeric_limits<long>::max();
                if (n >= 2 && trial % 4 == 0) a[1] = a[0];
                assert(matrix_det_arbitrary_mod(a, mod) == brute(a, mod));
            }
        }
    }
}
