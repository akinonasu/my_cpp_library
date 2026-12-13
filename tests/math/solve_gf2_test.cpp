#include "math/linear_algebra/solve_gf2.hpp"
#include <bit>
#include <cassert>
#include <initializer_list>
#include <random>
#include <string>
#include <vector>

std::vector<int> product(const std::vector<std::string>& a, const std::vector<int>& x) {
    std::vector<int> y(a.size());
    for (int i = 0; i < int(a.size()); ++i)
        for (int j = 0; j < int(x.size()); ++j)
            if (a[i][j] == '1') y[i] ^= x[j];
    return y;
}

int main() {
    // 係数行列も右辺も全列挙。像の大きさは 2^rank であることを使う。
    for (int m = 0; m <= 3; ++m) {
        for (int n = 0; n <= 4; ++n) {
            for (int mask = 0; mask < (1 << (m * n)); ++mask) {
                std::vector<std::string> a(m, std::string(n, '0'));
                for (int i = 0; i < m; ++i)
                    for (int j = 0; j < n; ++j) a[i][j] += mask >> (n * i + j) & 1;
                unsigned image = 0;
                for (int x = 0; x < (1 << n); ++x) {
                    int y = 0;
                    for (int i = 0; i < m; ++i)
                        y |= (std::popcount(unsigned((mask >> (i * n)) & x)) % 2) << i;
                    image |= 1U << y;
                }
                for (int rhs = 0; rhs < (1 << m); ++rhs) {
                    std::vector<int> b(m);
                    for (int i = 0; i < m; ++i) b[i] = rhs >> i & 1;
                    auto [rank, ok, x] = solve_gf2(n, a, b);
                    assert((1 << rank) == std::popcount(image));
                    assert(ok == bool(image >> rhs & 1));
                    if (ok) assert(int(x.size()) == n && product(a, x) == b);
                    else assert(x.empty());
                }
            }
        }
    }

    // 64 bit の境界での右辺、ピボット、途中列の XOR。列 0 と n-1 を除く全変数が自由。
    for (int n : {63, 64, 65, 127, 128, 129, 200000}) {
        std::vector<std::string> a(3, std::string(n, '0'));
        a[0][n - 1] = a[1][0] = a[1][n - 1] = a[2][0] = '1';
        auto res = solve_gf2(n, a, {1, 0, 1});
        assert(res.rank == 2 && res.solvable);
        std::vector<int> want(n);
        want[0] = want.back() = 1;
        assert(res.x == want);
        auto bad = solve_gf2(n, a, {1, 0, 0});
        assert(bad.rank == 2 && !bad.solvable && bad.x.empty());
    }

    std::mt19937 rng(20261213);
    for (int n : {63, 64, 65, 127, 128, 129, 1024}) {
        std::vector<std::string> a(n, std::string(n, '0'));
        std::vector<int> x(n);
        for (int i = 0; i < n; ++i) {
            a[i][i] = '1';
            for (int j = i + 1; j < n; ++j) a[i][j] += rng() & 1;
            x[i] = rng() & 1;
        }
        // 行を入れ替えても正則性と解は変わらない。
        for (int i = 0; i < n; ++i) a[i].swap(a[rng() % n]);
        auto res = solve_gf2(n, a, product(a, x));
        assert(res.rank == n && res.solvable && res.x == x);
    }
}
