#include "math/polynomial/fps_inv_2d.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

// 打ち切った二変数の積を直接計算して 1 に戻ることを確かめる。
void check(const std::vector<int>& a, int n, int m) {
    constexpr int mod = 998244353;
    auto g = fps_inv_2d(a, n, m);
    assert(a.size() == g.size());
    for (int x : g) assert(0 <= x && x < mod);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            long s = 0;
            for (int p = 0; p <= i; ++p)
                for (int q = 0; q <= j; ++q) s = (s + long(a[p * m + q]) * g[(i - p) * m + j - q]) % mod;
            assert((s + mod) % mod == (i == 0 && j == 0));
        }
    }
}

int main() {
    check({}, 0, 0);
    check({}, 3, 0);
    check({}, 0, 5);
    check({-1}, 1, 1);
    check({std::numeric_limits<int>::min(), -998244353, 0, std::numeric_limits<int>::max()}, 2, 2);
    // 1/(1-y²) に x の項が混ざらないこと（一次元化の桁上がり）。
    assert((fps_inv_2d({1, 0, -1, 0, 0, 0}, 2, 3) == std::vector{1, 0, 1, 0, 0, 0}));

    std::mt19937 rng(20261215);
    for (int n = 1; n <= 17; ++n) {
        for (int m = 1; m <= 17; ++m) {
            std::vector<int> a(n * m);
            for (int& x : a) x = int(rng());
            a[0] = int(rng() % 998244352) + 1;
            check(a, n, m);
        }
    }
    // 1/(1-x)(1-y) の係数は全て 1。縦長・横長の配列でも確認する。
    for (int n : {2, 257, 4097}) {
        int m = 8194 / n;
        std::vector<int> a(n * m);
        a[0] = a[m + 1] = 1;
        a[1] = a[m] = -1;
        assert(fps_inv_2d(a, n, m) == std::vector<int>(n * m, 1));
    }
}
