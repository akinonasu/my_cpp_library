#include "math/polynomial/interpolate_consecutive.hpp"
#include "math/modular/modint.hpp"
#include "math/modular/modint_fast.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <vector>

template <class T>
void check(int max_n) {
    std::mt19937 rng(712033);
    for (int trial = 0; trial < 400; ++trial) {
        int n = 1 + int(rng() % max_n);
        std::vector<T> c(n), y(n);
        for (auto& v : c) v = T(int(rng() % 2001) - 1000);
        auto eval = [&](T x) {
            T ans = 0;
            for (int i = n - 1; i >= 0; --i) ans = ans * x + c[i];
            return ans;
        };
        for (int i = 0; i < n; ++i) y[i] = eval(i);
        for (int j = 0; j < n; ++j) assert(interpolate_consecutive(y, j) == y[j]);
        for (long x : {LONG_MIN, -1L, long(n), LONG_MAX, long(rng())})
            assert(interpolate_consecutive(y, x) == eval(T(x)));
    }
}

int main() {
    assert(interpolate_consecutive<mint>({}, 10) == 0);
    assert(interpolate_consecutive<mint>({7}, LONG_MAX) == 7);
    assert(interpolate_consecutive<mint>({0, 1, 4}, -2) == 4);
    check<mint>(24);
    check<fps_mint>(24);
    check<StaticModInt<5>>(5);  // 標本数が素数法に等しい場合も扱える。
    check<StaticModInt<35>>(5);
    dmint::set_mod(101);
    check<dmint>(24);

    std::vector<mint> y(200000);
    for (int i = 0; i < int(y.size()); ++i) y[i] = mint(i) * i + 3;
    assert(interpolate_consecutive(y, 1000000000L) == mint(1000000000L).pow(2) + 3);
}
