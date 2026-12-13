#include "math/convolution/subset_convolution.hpp"
#include "math/modular/modint.hpp"
#include <bit>
#include <cassert>
#include <random>
#include <vector>

template <class T>
void check(const std::vector<T>& a, const std::vector<T>& b) {
    int n = int(a.size());
    std::vector<T> expected(n);
    for (int s = 0; s < n; ++s) {
        for (int t = s;; t = (t - 1) & s) {
            expected[s] += a[t] * b[s ^ t];
            if (t == 0) break;
        }
    }
    assert(subset_convolution(a, b) == expected);
}

int main() {
    check<long>({}, {});
    check<long>({-7}, {9});
    check<long>({0, 1}, {0, 1});  // 重なりがある組は数えない
    check<long>({1, 2, 3, 4}, {5, 6, 7, 8});
    for (int i = 0; i < 16; ++i) {
        for (int j = 0; j < 16; ++j) {
            std::vector<int> a(16), b(16);
            a[i] = b[j] = 1;
            check(a, b);
        }
    }
    std::mt19937 rng(20261213);
    for (int m = 0; m <= 9; ++m) {
        for (int it = 0; it < 80; ++it) {
            std::vector<long> a(1 << m), b(1 << m);
            for (long& v : a) v = int(rng() % 201) - 100;
            for (long& v : b) v = int(rng() % 201) - 100;
            check(a, b);
            using M = StaticModInt<12>;  // 逆元が存在しない場合も含む
            check(std::vector<M>(a.begin(), a.end()), std::vector<M>(b.begin(), b.end()));
        }
    }
    std::vector<long> ones(1 << 15, 1);
    auto c = subset_convolution(ones, ones);
    for (int s = 0; s < int(c.size()); ++s) assert(c[s] == (1L << std::popcount(unsigned(s))));
}
