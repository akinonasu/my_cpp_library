#include "math/modint.hpp"
#include "math/polynomial/exponential_power_sum.hpp"

#include <cassert>
#include <climits>
#include <random>

// 小さい法では i^d が周期 p なので、無限和も 1 周分を等比級数でまとめて照合できる。
template <int P>
void check_small_prime() {
    using M = StaticModInt<P>;
    for (int d = 0; d <= P - 2; ++d) {
        for (int a = 0; a < P; ++a) {
            M r = a, sum = 0;
            for (int n = 0; n <= 2 * P + 1; ++n) {
                assert(exponential_power_sum(r, d, n) == sum);
                if (n == P && r != 1) assert(exponential_power_sum_limit(r, d) == sum / (1 - r.pow(P)));
                sum += r.pow(n) * M(n).pow(d);
            }
        }
    }
}

int main() {
    check_small_prime<2>();
    check_small_prime<3>();
    check_small_prime<5>();
    check_small_prime<11>();
    check_small_prime<17>();

    std::mt19937 rng(79035);
    for (int t = 0; t < 1000; ++t) {
        int d = int(rng() % 101), n = int(rng() % 500);
        mint r = rng(), sum = 0;
        for (int i = 0; i < n; ++i) sum += r.pow(i) * mint(i).pow(d);
        assert(exponential_power_sum(r, d, n) == sum);
    }

    for (long n : {long(mint::mod()), long(mint::mod()) + 1, LONG_MAX}) {
        mint x = n;
        assert(exponential_power_sum(mint(1), 1, n) == x * (x - 1) / 2);
        assert(exponential_power_sum(mint(2), 0, n) == mint(2).pow(n) - 1);
        assert(exponential_power_sum(mint(2), 1, n) == 2 + (x - 2) * mint(2).pow(n));
    }
    mint r = 37;
    assert(exponential_power_sum_limit(r, 2) == r * (1 + r) / (1 - r).pow(3));
}
