#include "math/convolution/mul_mod2n_convolution.hpp"

#include <bit>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

// 第 2 引数の非零要素ごとに積の行き先を直接調べる。
void check(const std::vector<int>& a, const std::vector<int>& b) {
    constexpr int mod = 998244353;
    int n = int(a.size());
    std::vector<int> expected(n);
    for (int j = 0; j < n; ++j) {
        if (b[j] == 0) continue;
        for (int i = 0; i < n; ++i) {
            int k = int(long(i) * j % n);
            expected[k] = int(((expected[k] + long(a[i]) * b[j]) % mod + mod) % mod);
        }
    }
    assert(mul_mod2n_convolution(a, b) == expected);
}

int main() {
    constexpr int lo = std::numeric_limits<int>::min(), hi = std::numeric_limits<int>::max();
    check({lo}, {hi});
    check({lo, hi}, {hi, lo});
    for (int n = 1; n <= 32; n *= 2) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                std::vector<int> a(n), b(n);
                a[i] = b[j] = 1;
                check(a, b);
            }
        }
    }
    std::mt19937 rng(25129);
    std::uniform_int_distribution<int> value(lo, hi);
    for (int t = 0; t < 500; ++t) {
        int n = 1 << (t % 9);
        std::vector<int> a(n), b(n);
        for (int& x : a) x = value(rng);
        for (int& x : b) x = value(rng);
        check(a, b);
    }

    // i の末尾の 0 が p 個のとき、2^p の倍数の各出力には n/2 組ずつ寄与する。
    int n = 1 << 13;
    std::vector<int> ones(n, 1);
    auto c = mul_mod2n_convolution(ones, ones);
    assert(c[0] == n + 13 * (n / 2));
    for (int k = 1; k < n; ++k) assert(c[k] == (1 + std::countr_zero(unsigned(k))) * (n / 2));

    // Library Checker の最大長。0、単位元、符号反転、2 倍、最上位ビットへの集約を重ねる。
    n = 1 << 20;
    std::vector<int> a(n), b(n);
    for (int& x : a) x = value(rng);
    b[0] = 3;
    b[1] = 1;
    b[n - 1] = -7;
    b[2] = hi;
    b[n / 2] = lo;
    check(a, b);
}
