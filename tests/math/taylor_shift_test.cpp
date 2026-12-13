#include "math/polynomial/taylor_shift.hpp"
#include "math/modular/modint.hpp"
#include "math/modular/modint_fast.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <vector>

void check(const std::vector<long>& a, long c) {
    // Horner 法で g(x) <- (x+c)g(x) + a[i] を繰り返す。
    int n = int(a.size());
    std::vector<mint> g(n);
    for (int i = n - 1; i >= 0; --i) {
        for (int k = n - i - 1; k > 0; --k) g[k] = g[k - 1] + g[k] * c;
        g[0] = g[0] * c + a[i];
    }
    auto shifted = taylor_shift(a, c);
    assert(int(shifted.size()) == n);
    for (int i = 0; i < n; ++i) assert(shifted[i] == long(g[i].val()));
    assert(taylor_shift(std::vector<mint>(a.begin(), a.end()), mint(c)) == g);
    auto fast = taylor_shift(std::vector<fps_mint>(a.begin(), a.end()), c);
    for (int i = 0; i < n; ++i) assert(fast[i].val() == g[i].val());
}

int main() {
    check({}, 0);
    check({LONG_MIN}, LONG_MAX);
    check({LONG_MAX, -1, 0, LONG_MIN}, LONG_MIN);
    check({0, 2, 1, 0, 0}, 998244353);
    assert((taylor_shift({1, 2, 3}, 4) == std::vector<int>{57, 26, 3}));
    std::mt19937 rng(142932);
    for (int n : {1, 2, 31, 32, 33, 63, 64, 65, 127, 128, 129}) {
        for (int rep = 0; rep < 40; ++rep) {
            std::vector<long> a(n);
            for (auto& v : a) v = long(rng()) - (1L << 31);
            check(a, rep ? long(rng()) - (1L << 31) : 0);
        }
    }

    std::vector<int> a(200000);
    for (int& v : a) v = int(rng() % mint::mod());
    auto b = taylor_shift(a, LONG_MAX);
    assert(taylor_shift(b, -LONG_MAX) == a);
    for (mint x : {mint(0), mint(1), mint(-971)}) {
        mint lhs = 0, rhs = 0;
        for (int i = int(a.size()) - 1; i >= 0; --i) {
            lhs = lhs * x + b[i];
            rhs = rhs * (x + LONG_MAX) + a[i];
        }
        assert(lhs == rhs);
    }
}
