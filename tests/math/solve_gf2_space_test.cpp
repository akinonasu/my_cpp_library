#include <bit>
#include <cassert>
#include <initializer_list>
#include <string>
#include <vector>
#include "math/solve_gf2.hpp"

int main() {
    // 係数行列と右辺を全列挙し、返された基底で生成できる解の集合を照合する。
    for (int m = 0; m <= 3; ++m) {
        for (int n = 0; n <= 4; ++n) {
            for (int mask = 0; mask < (1 << (m * n)); ++mask) {
                std::vector<std::string> a(m, std::string(n, '0'));
                for (int i = 0; i < m; ++i)
                    for (int j = 0; j < n; ++j) a[i][j] += mask >> (i * n + j) & 1;
                std::vector<unsigned> want(1 << m);
                for (int x = 0; x < (1 << n); ++x) {
                    int y = 0;
                    for (int i = 0; i < m; ++i) y |= (std::popcount(unsigned((mask >> (i * n)) & x)) % 2) << i;
                    want[y] |= 1U << x;
                }
                for (int rhs = 0; rhs < (1 << m); ++rhs) {
                    std::vector<int> b(m);
                    for (int i = 0; i < m; ++i) b[i] = rhs >> i & 1;
                    auto [r, ok, x, basis] = solve_gf2_space(n, a, b);
                    auto single = solve_gf2(n, a, b);
                    assert(r == single.rank && ok == single.solvable && x == single.x);
                    assert(ok == bool(want[rhs]));
                    if (!ok) {
                        assert(x.empty() && basis.empty());
                        continue;
                    }
                    assert(int(basis.size()) == n - r);
                    unsigned got = 0;
                    for (int t = 0; t < (1 << (n - r)); ++t) {
                        int v = 0;
                        for (int j = 0; j < n; ++j) {
                            int bit = x[j];
                            for (int i = 0; i < n - r; ++i)
                                if (t >> i & 1) bit ^= basis[i][j] - '0';
                            v |= bit << j;
                        }
                        assert(!(got >> v & 1));
                        got |= 1U << v;
                    }
                    assert(got == want[rhs]);
                }
                if (n == m) {
                    auto [ok, inv] = inverse_gf2(a);
                    assert(ok == (want[0] == 1U));
                    if (!ok)
                        assert(inv.empty());
                    else
                        for (int i = 0; i < n; ++i)
                            for (int j = 0; j < n; ++j) {
                                int bit = 0;
                                for (int k = 0; k < n; ++k) bit ^= (a[i][k] - '0') & (inv[k][j] - '0');
                                assert(bit == (i == j));
                            }
                }
            }
        }
    }

    // 64 ビット境界をまたぐ正則な二重対角行列。逆は上三角部分がすべて 1。
    for (int n : {63, 64, 65, 127, 128, 129}) {
        std::vector<std::string> a(n, std::string(n, '0'));
        for (int i = 0; i < n; ++i) {
            a[i][i] = '1';
            if (i + 1 < n) a[i][i + 1] = '1';
        }
        auto [ok, inv] = inverse_gf2(a);
        assert(ok);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) assert(inv[i][j] == '0' + (i <= j));
        a.pop_back();
        auto res = solve_gf2_space(n, a, std::vector<int>(n - 1));
        assert(res.solvable && res.basis == std::vector<std::string>{std::string(n, '1')});
    }
}
