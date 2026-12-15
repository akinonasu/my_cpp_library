#include <bit>
#include <cassert>
#include <random>
#include <vector>
#include "math/modint.hpp"
#include "math/polynomial/set_power_series_log.hpp"

// 最小要素を含むブロックを固定し、全ての集合分割の重みの和を O(3^n) で復元する。
template <class T>
void check(const std::vector<T>& a) {
    auto c = set_power_series_log(a);
    assert(c.size() == a.size() && c[0] == T{});
    std::vector<T> sum(a.size());
    sum[0] = T(1);
    for (int s = 1; s < int(a.size()); ++s) {
        int bit = s & -s;
        for (int t = s; t; t = (t - 1) & s) {
            if (t & bit) sum[s] += c[t] * sum[s ^ t];
        }
    }
    assert(sum == a);
}

int main() {
    check<int>({1});
    check<long>({1, -2});
    assert((set_power_series_log<int>({1, 2, 3, 10}) == std::vector{0, 2, 3, 4}));
    std::mt19937 rng(20261215);
    for (int n = 0; n <= 9; ++n) {
        for (int rep = 0; rep < 40; ++rep) {
            std::vector<mint> a(1 << n);
            for (auto& x : a) x = rng();
            a[0] = 1;
            check(a);

            // 階乗で割れない法でも成立する。
            std::vector<StaticModInt<12>> b(1 << n);
            for (auto& x : b) x = rng();
            b[0] = 1;
            check(b);
        }
    }

    // 全係数 1 は各 (1 + x_i) の積。対数には単元集合だけが残る。
    auto c = set_power_series_log(std::vector<mint>(1 << 15, 1));
    for (int i = 0; i < int(c.size()); ++i) assert(c[i] == mint(std::has_single_bit(unsigned(i))));
}
