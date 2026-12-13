#include "math/convolution/divisor_convolution.hpp"
#include "math/modular/modint.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

template <class T>
void check(const std::vector<T>& a, const std::vector<T>& b) {
    int n = int(a.size());
    std::vector<T> div(n), mul(n), gcd(n), lcm(n);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i % j == 0) div[i - 1] += a[j - 1];
            if (j % i == 0) mul[i - 1] += a[j - 1];
            gcd[std::gcd(i, j) - 1] += a[i - 1] * b[j - 1];
            int k = std::lcm(i, j);
            if (k <= n) lcm[k - 1] += a[i - 1] * b[j - 1];
        }
    }
    auto x = a, y = a;
    divisor_zeta_transform(x);
    multiple_zeta_transform(y);
    assert(x == div && y == mul);
    divisor_zeta_transform(x, true);
    multiple_zeta_transform(y, true);
    assert(x == a && y == a);
    assert(gcd_convolution(a, b) == gcd);
    assert(lcm_convolution(a, b) == lcm);
}

int main() {
    check<long>({}, {});
    check<long>({7}, {-4});
    check<int>({0, 1, 0}, {0, 0, 1});  // lcm(2, 3) は集計範囲外
    std::mt19937 rng(411237);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = int(rng() % 65);
        std::vector<long> a(n), b(n);
        for (long& v : a) v = int(rng() % 101) - 50;
        for (long& v : b) v = int(rng() % 101) - 50;
        check(a, b);
        using M = StaticModInt<12>;
        check(std::vector<M>(a.begin(), a.end()), std::vector<M>(b.begin(), b.end()));
    }

    int n = 200000;
    std::vector<long> a(n, 1), unit(n);
    unit[0] = 1;
    assert(lcm_convolution(a, unit) == a);
    auto c = gcd_convolution(a, a);
    assert(std::accumulate(c.begin(), c.end(), 0L) == long(n) * n);
    multiple_zeta_transform(c);
    for (int i = 1; i <= n; ++i) assert(c[i - 1] == long(n / i) * (n / i));
}
