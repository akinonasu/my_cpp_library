#include "math/polynomial/fps_compositional_inverse.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;

// ホーナー法と筆算で a(b(x)) = x (mod x^n) を独立に照合する。
void check_identity(const std::vector<int>& a, const std::vector<int>& b, int n) {
    std::vector<int> h(n);
    for (int k = std::min(n, int(a.size())) - 1; k >= 0; --k) {
        std::vector<int> next(n);
        next[0] = a[k] % mod;
        for (int i = 0; i < n; ++i) {
            for (int j = 1; j < int(b.size()) && i + j < n; ++j) next[i + j] = int((next[i + j] + long(h[i]) * b[j]) % mod);
        }
        h.swap(next);
    }
    for (int i = 0; i < n; ++i) assert((h[i] + mod) % mod == (i == 1));
}

void check(const std::vector<int>& f, int n) {
    auto g = fps_compositional_inverse(f, n);
    assert(int(g.size()) == n);
    for (int x : g) assert(0 <= x && x < mod);
    check_identity(f, g, n);
    check_identity(g, f, n);
}
} // namespace

int main() {
    assert(fps_compositional_inverse({}, 0).empty());
    assert(fps_compositional_inverse({}, 1) == std::vector<int>{0});
    assert((fps_compositional_inverse({0, 1, -1}, 6) == std::vector<int>{0, 1, 1, 2, 5, 14}));
    for (int n = 2; n <= 17; ++n) check({-mod, INT_MIN, -1, INT_MAX}, n);

    std::mt19937 rng(762359);
    for (int rep = 0; rep < 600; ++rep) {
        int n = 2 + int(rng() % 49);
        std::vector<int> f(2 + rng() % (n + 5));
        for (int& x : f) x = int(rng());
        f[0] = (rep % 3 - 1) * mod;
        if (f[1] % mod == 0) f[1] = 1;
        check(f, n);
    }

    // x/(1-x) の合成逆元は x/(1+x)。
    int n = 4097;
    std::vector<int> f(n, 1);
    f[0] = 0;
    auto g = fps_compositional_inverse(f, n);
    for (int i = 1; i < n; ++i) assert(g[i] == (i % 2 ? 1 : mod - 1));

    // x + x^m の逆元は x - x^m + m x^(2m-1) (mod x^(2m))。偶数長の末尾の補正を確認する。
    for (int m : {2, 3, 127, 128, 129}) {
        std::vector<int> a(m + 1), expected(2 * m);
        a[1] = a[m] = 1;
        expected[1] = 1;
        expected[m] = mod - 1;
        expected[2 * m - 1] = m;
        assert(fps_compositional_inverse(a, 2 * m) == expected);
    }
}
