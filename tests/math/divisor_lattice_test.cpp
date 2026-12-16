#include "math/divisor_lattice.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <vector>

template <class T>
void check(const DivisorLattice& lattice, const std::vector<T>& a) {
    int n = lattice.size();
    const auto& d = lattice.divisors();
    std::vector<T> div(n), mul(n);
    for (int i = 0; i < n; ++i) {
        assert(lattice.index(d[i]) == i);
        for (int j = 0; j < n; ++j) {
            if (d[i] % d[j] == 0) {
                div[i] += a[j];
                mul[j] += a[i];
            }
        }
    }
    auto x = a, y = a;
    lattice.divisor_zeta_transform(x);
    lattice.multiple_zeta_transform(y);
    assert(x == div && y == mul);
    lattice.divisor_zeta_transform(x, true);
    lattice.multiple_zeta_transform(y, true);
    assert(x == a && y == a);
}

int main() {
    DivisorLattice twelve(12);
    assert((twelve.divisors() == std::vector<long>{1, 2, 4, 3, 6, 12}));
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    twelve.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[1 2 4 3 6 12]\n");
#else
    assert(out.str().empty());
#endif

    std::mt19937 rng(349);
    for (int m = 1; m <= 1000; ++m) {
        DivisorLattice lattice(m);
        assert(lattice.divisors().front() == 1 && lattice.divisors().back() == m);
        auto d = lattice.divisors();
        std::sort(d.begin(), d.end());
        std::vector<long> expected;
        for (int i = 1; i <= m; ++i) {
            if (m % i == 0)
                expected.push_back(i);
            else
                assert(lattice.index(i) == -1);
        }
        assert(d == expected);
        assert(lattice.index(0) == -1 && lattice.index(-1) == -1 && lattice.index(m + 1) == -1);
        std::vector<long> a(lattice.size());
        for (long& x : a) x = int(rng() % 101) - 50;
        check(lattice, a);
        check(lattice, std::vector<StaticModInt<12>>(a.begin(), a.end()));
    }

    // 大きな素数、素数べき、long の上限を含む合成数。
    for (long m : {(1L << 61) - 1, 1L << 62, 10000000000000000L, std::numeric_limits<long>::max()}) {
        DivisorLattice lattice(m);
        assert(lattice.index(m) == lattice.size() - 1);
        assert(lattice.index(std::numeric_limits<long>::min()) == -1);
        std::vector<long> a(lattice.size());
        for (long& x : a) x = int(rng() % 101) - 50;
        check(lattice, a);
    }
}
