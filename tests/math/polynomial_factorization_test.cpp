#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "math/polynomial/polynomial_factorization.hpp"

using Poly = std::vector<int>;
using Factors = std::vector<std::pair<Poly, int>>;

Poly product(const Poly& a, const Poly& b, int p) {
    Poly c(a.size() + b.size() - 1);
    for (int i = 0; i < int(a.size()); ++i)
        for (int j = 0; j < int(b.size()); ++j) c[i + j] = int((c[i + j] + long(a[i]) * b[j]) % p);
    return c;
}

Poly monic(int n, int id, int p) {
    Poly a(n + 1);
    a[n] = 1;
    for (int i = 0; i < n; ++i, id /= p) a[i] = id % p;
    return a;
}

// 低次数のモニック多項式を全列挙し、試し割りで既約性を確認する。
bool irreducible(const Poly& f, int p) {
    int n = int(f.size()) - 1;
    for (int d = 1, count = 1; 2 * d <= n; ++d) {
        count *= p;
        for (int i = 0; i < count; ++i) {
            auto g = monic(d, i, p), r = f;
            while (int(r.size()) > d) {
                int k = int(r.size()) - d - 1;
                for (int j = 0; j < d; ++j) r[k + j] = (r[k + j] + p * p - r.back() * g[j]) % p;
                r.pop_back();
            }
            if (r == Poly(d)) return false;
        }
    }
    return true;
}

int main() {
    auto c = factorize_polynomial({-1, 3, 0}, 3);
    assert(c.leading == 2 && c.factors.empty());
    auto z = factorize_polynomial({1, 0, 0, 0, 0, 0, 1}, 2);
    assert((z.factors == Factors{{{1, 1}, 2}, {{1, 1, 1}, 2}}));

    for (auto [p, limit] : {std::pair{2, 10}, {3, 7}, {5, 5}}) {
        for (int n = 0, count = 1; n <= limit; ++n, count *= p) {
            for (int i = 0; i < count; ++i) {
                Poly f = monic(n, i, p), prev;
                auto [leading, factors] = factorize_polynomial(f, p);
                assert(leading == 1);
                Poly a{leading};
                for (const auto& [g, e] : factors) {
                    assert(prev < g && g.size() >= 2 && g.back() == 1 && e >= 1);
                    for (int x : g) assert(0 <= x && x < p);
                    assert(irreducible(g, p));
                    for (int j = 0; j < e; ++j) a = product(a, g, p);
                    prev = g;
                }
                assert(a == f);
            }
        }
    }

    // p ≡ 3 (mod 4) なので (x+a)²+1 は既約。異なる二次因子と重複度を確認する。
    constexpr int p = std::numeric_limits<int>::max();
    Factors expected{{{1, 0, 1}, 20}, {{2, 2, 1}, 15}, {{2, p - 2, 1}, 15}};
    Poly f{p - 1};
    for (const auto& [g, e] : expected)
        for (int i = 0; i < e; ++i) f = product(f, g, p);
    f.back() = std::numeric_limits<int>::min();
    f.push_back(-p);
    auto a = factorize_polynomial(f, p);
    assert(a.leading == p - 1 && a.factors == expected);
}
