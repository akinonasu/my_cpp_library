#include "math/convolution/dirichlet_inverse.hpp"

#include <cassert>
#include <random>
#include <vector>
#include "math/modint.hpp"
#include "math/quotient_ranges.hpp"

// 全ての正整数 i <= n で約数を列挙して逆元を作り、最後に商列に絞る。
template <class T>
void check(int n, T first, std::mt19937& rng) {
    std::vector<T> f(n + 1), g(n + 1);
    f[1] = first;
    g[1] = T(1) / first;
    for (int i = 2; i <= n; ++i) {
        f[i] = int(rng() % 33) - 16;
        T sum = f[i] * g[1];
        for (int d = 2; d <= i / d; ++d) {
            if (i % d) continue;
            sum += f[d] * g[i / d];
            if (d != i / d) sum += f[i / d] * g[d];
        }
        g[i] = -sum / first;
    }
    std::vector<T> input, expected;
    for (int i = 1; i <= n; ++i) {
        f[i] += f[i - 1];
        g[i] += g[i - 1];
        if (n / (n / i) != i) continue;
        input.push_back(f[i]);
        expected.push_back(g[i]);
    }
    assert(dirichlet_inverse_prefix_sums(n, input) == expected);
}

int main() {
    assert(dirichlet_inverse_prefix_sums<long>(0, {}).empty());
    std::mt19937 rng(123456);
    for (int n = 1; n <= 1000; ++n) {
        check(n, mint(rng() % (mint::mod() - 1) + 1), rng);
        check(n, StaticModInt<12>(5), rng);
    }
    check(100000, mint(7), rng);

    // f(1) = -1, f(2) = 1、他は 0。逆元は 2 のべきでのみ -1 になる。
    long n = 1'000'000'000;
    std::vector<long> input, expected;
    long power = 1, total = 0;
    for_each_quotient(n, [&](long, long r, long) {
        while (power < r) {
            --total;
            power *= 2;
        }
        input.push_back(r == 2 ? -1 : 0);
        expected.push_back(total);
    });
    assert(dirichlet_inverse_prefix_sums(n, input) == expected);
}
