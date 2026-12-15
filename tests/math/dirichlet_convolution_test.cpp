#include <cassert>
#include <random>
#include <vector>
#include "math/convolution/dirichlet_convolution.hpp"
#include "math/modint.hpp"
#include "math/quotient_ranges.hpp"

// 正整数全体で積を直接計算し、最後に必要な累積和だけ抜き出す。
template <class T>
void check(int n, std::mt19937& rng) {
    std::vector<T> a(n + 1), b(n + 1), c(n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] = int(rng() % 33) - 16;
        b[i] = int(rng() % 33) - 16;
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n / i; ++j) c[i * j] += a[i] * b[j];
    }
    for (int i = 1; i <= n; ++i) {
        a[i] += a[i - 1];
        b[i] += b[i - 1];
        c[i] += c[i - 1];
    }
    std::vector<T> f, g, h;
    for (int i = n; i >= 1; --i) {
        int x = n / i;
        if (n / (i + 1) == x) continue;
        f.push_back(a[x]);
        g.push_back(b[x]);
        h.push_back(c[x]);
    }
    assert(dirichlet_convolution_prefix_sums(n, f, g) == h);
}

int main() {
    std::mt19937 rng(60521);
    for (int n = 0; n <= 1000; ++n) {
        check<long>(n, rng);
        check<StaticModInt<12>>(n, rng);
    }

    // 商の切り替わりが多い大きな n。定数列同士の積は約数の個数になる。
    long n = 1'000'000'000;
    std::vector<long> ones;
    long total = 0;
    for_each_quotient(n, [&](long l, long r, long q) {
        ones.push_back(r - 1);
        total += (r - l) * q;
    });
    assert(dirichlet_convolution_prefix_sums(n, ones, ones).back() == total);
    std::vector<long> unit(ones.size(), 1);
    for (long& x : ones) x = rng();
    assert(dirichlet_convolution_prefix_sums(n, unit, ones) == ones);
}
