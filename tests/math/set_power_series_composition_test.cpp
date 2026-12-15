#include "math/polynomial/set_power_series_composition.hpp"

#include <bit>
#include <cassert>
#include <random>
#include <vector>
#include "math/modint.hpp"

// 部分集合を直接列挙し、s の各べきを 1 から順に作って足し合わせる。
template <class T>
void check(const std::vector<T>& f, const std::vector<T>& s) {
    int size = int(s.size());
    std::vector<T> expected(size), power(size);
    power[0] = 1;
    for (auto a : f) {
        std::vector<T> next(size);
        for (int mask = 0; mask < size; ++mask) {
            expected[mask] += a * power[mask];
            for (int sub = mask;; sub = (sub - 1) & mask) {
                next[mask] += power[sub] * s[mask ^ sub];
                if (sub == 0) break;
            }
        }
        power.swap(next);
    }
    assert(set_power_series_composition(f, s) == expected);
}

int main() {
    check<int>({}, {3});
    check<int>({1, -2, 3}, {-4});
    check<int>({-2, 5}, {0, 3, -1, 4});
    assert((set_power_series_composition<int>({0, 0, 1}, {2, 1, 3, 4}) == std::vector{4, 4, 12, 22}));

    std::mt19937 rng(20261215);
    for (int n = 0; n <= 8; ++n) {
        for (int m = 0; m <= 16; ++m) {
            std::vector<mint> f(m), s(1 << n);
            for (auto& x : f) x = rng();
            for (auto& x : s) x = rng();
            check(f, s);
            s[0] = 0;
            check(f, s);

            // 階乗で割れない合成数の法も確認する。
            std::vector<StaticModInt<12>> g(m), t(1 << n);
            for (auto& x : g) x = rng();
            for (auto& x : t) x = rng();
            check(g, t);
        }
    }

    // s = ∏(1 + x_i) なら s^k = ∏(1 + k x_i)。高次の項も定数項を通じて寄与する。
    std::vector<mint> f(100000);
    f.back() = 1;
    auto c = set_power_series_composition(f, std::vector<mint>(1 << 14, 1));
    for (int mask = 0; mask < (1 << 14); ++mask) assert(c[mask] == mint(99999).pow(std::popcount(unsigned(mask))));
}
