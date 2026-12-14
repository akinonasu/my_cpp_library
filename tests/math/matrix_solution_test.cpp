#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using F = StaticModInt<3>;
using Vec = std::vector<F>;

int power3(int n) {
    int x = 1;
    while (n--) x *= 3;
    return x;
}

Vec digits(int mask, int n) {
    Vec x(n);
    for (auto& v : x) {
        v = mask % 3;
        mask /= 3;
    }
    return x;
}

int encode(const Vec& v) {
    int mask = 0;
    for (int i = int(v.size()) - 1; i >= 0; --i) mask = 3 * mask + int(v[i].val());
    return mask;
}

int main() {
    // F_3 上で全行列・全右辺を試し、特解と基底が生成する解を全列挙と比較する。
    for (int n = 0; n <= 3; ++n) {
        for (int m = 0; m <= 3 && n * m <= 6; ++m) {
            int h = power3(n), w = power3(m);
            for (int mask = 0; mask < power3(n * m); ++mask) {
                Matrix<F> a(n, m);
                int z = mask;
                for (int i = 0; i < n; ++i) {
                    a[i] = digits(z, m);
                    z /= w;
                }
                std::vector<unsigned> solutions(h);
                for (int x = 0; x < w; ++x) solutions[encode(a * digits(x, m))] |= 1U << x;
                for (int rhs = 0; rhs < h; ++rhs) {
                    auto b = digits(rhs, n);
                    auto [ok, c, basis] = a.solve_all(b);
                    auto [found, one] = a.solve(b);
                    assert(ok == bool(solutions[rhs]) && found == ok && one == c);
                    if (!ok) {
                        assert(c.empty() && basis.empty());
                        continue;
                    }
                    assert(int(c.size()) == m && int(basis.size()) <= m);
                    unsigned seen = 0;
                    for (int i = 0; i < power3(int(basis.size())); ++i) {
                        auto x = c;
                        int k = i;
                        for (const auto& v : basis) {
                            assert(int(v.size()) == m);
                            for (int j = 0; j < m; ++j) x[j] += F(k % 3) * v[j];
                            k /= 3;
                        }
                        unsigned bit = 1U << encode(x);
                        assert(!(seen & bit));
                        seen |= bit;
                    }
                    assert(seen == solutions[rhs]);
                }
                if (n != m) continue;
                auto [ok, inv] = a.inverse();
                assert(ok == (solutions[0] == 1U));
                assert(inv.height() == (ok ? n : 0) && inv.width() == (ok ? n : 0));
                if (!ok) continue;
                for (auto p : {a * inv, inv * a})
                    for (int i = 0; i < n; ++i) assert(p[i] == Matrix<F>::identity(n)[i]);
            }
        }
    }

    // 解を 1 つだけ求めるとき、自由変数の個数の二乗に比例する領域は取らない。
    Matrix<mint> wide(1, 100000);
    wide[0].back() = 1;
    auto [ok, x] = wide.solve({3});
    assert(ok && x.back() == 3 && x.front() == 0);
}
