#include "math/polynomial/set_power_series_projection.hpp"

#include <cassert>
#include <random>
#include <vector>
#include "math/modint.hpp"

// 部分集合を全列挙して s のべきを 1 から順に作り、各段階で内積を取る。
template <class T>
void check(const std::vector<T>& s, const std::vector<T>& w, int m) {
    int size = int(s.size());
    std::vector<T> power(size), expected(m);
    power[0] = 1;
    for (int i = 0; i < m; ++i) {
        for (int mask = 0; mask < size; ++mask) expected[i] += w[mask] * power[mask];
        if (i + 1 == m) break;
        std::vector<T> next(size);
        for (int mask = 0; mask < size; ++mask) {
            for (int sub = mask;; sub = (sub - 1) & mask) {
                next[mask] += s[sub] * power[mask ^ sub];
                if (sub == 0) break;
            }
        }
        power.swap(next);
    }
    assert(set_power_series_projection(s, w, m) == expected);
}

int main() {
    check<int>({2}, {1}, 0);
    check<int>({-2}, {-5}, 10);
    check<int>({0, -1, 2, -4}, {2, 3, 5, 7}, 6);
    assert((set_power_series_projection<int>({2, 1, 3, 4}, {0, 0, 0, 1}, 3) == std::vector{0, 4, 22}));
    assert((set_power_series_projection<int>({0, 1, 1, 1, 1, 1, 1, 1}, {0, 0, 0, 0, 0, 0, 0, 1}, 5) == std::vector{0, 1, 6, 6, 0}));

    std::mt19937 rng(20261215);
    for (int n = 0; n <= 8; ++n) {
        for (int m = 0; m <= 16; ++m) {
            std::vector<mint> s(1 << n), w(1 << n);
            for (auto& x : s) x = rng();
            for (auto& x : w) x = rng();
            check(s, w, m);
            s[0] = 0;
            check(s, w, m);

            // 階乗の逆元が存在しない場合も照合する。
            std::vector<StaticModInt<12>> a(1 << n), b(1 << n);
            for (auto& x : a) x = rng();
            for (auto& x : b) x = rng();
            check(a, b, m);
        }
    }

    // s = ∏(1 + x_j) なら s^i = ∏(1 + i x_j)。全係数の和は (1+i)^n。
    std::vector<mint> ones(1 << 14, 1);
    auto c = set_power_series_projection(ones, ones, 100000);
    for (int i = 0; i < 100000; ++i) assert(c[i] == mint(1 + i).pow(14));
}
