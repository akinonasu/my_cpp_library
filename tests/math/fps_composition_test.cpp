#include "math/polynomial/fps_composition.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;

int norm(long x) {
    x %= mod;
    return int(x < 0 ? x + mod : x);
}

// ホーナー法と筆算で、各乗算を n 項で打ち切る。
std::vector<int> naive(const std::vector<int>& f, const std::vector<int>& g, int n) {
    std::vector<int> a(n);
    for (int k = std::min(n, int(f.size())) - 1; k >= 0; --k) {
        std::vector<int> b(n);
        b[0] = norm(f[k]);
        for (int i = 0; i < n; ++i) {
            for (int j = 1; j < int(g.size()) && i + j < n; ++j) b[i + j] = norm(b[i + j] + long(a[i]) * g[j]);
        }
        a.swap(b);
    }
    return a;
}
} // namespace

int main() {
    assert(fps_compose({}, {}, 0).empty());
    assert(fps_compose({}, {0, 1}, 3) == std::vector<int>(3));
    assert(fps_compose({-1, 2}, {}, 3) == std::vector<int>({mod - 1, 0, 0}));
    assert(fps_compose({1, 2, 3}, {0, 1, 1}, 5) == std::vector<int>({1, 2, 5, 6, 3}));
    const std::vector<int> f = {INT_MIN, INT_MAX, -1, 3}, g = {-mod, INT_MIN, 2, INT_MAX};
    for (int n = 1; n <= 16; ++n) assert(fps_compose(f, g, n) == naive(f, g, n));

    std::mt19937 rng(762357);
    for (int rep = 0; rep < 600; ++rep) {
        int n = 1 + int(rng() % 70);
        std::vector<int> a(rng() % (n + 6)), b(rng() % (n + 6));
        for (int& x : a) x = int(rng());
        int lead = rep % 2 ? 1 : 1 + int(rng() % n);
        for (int i = lead; i < int(b.size()); ++i) b[i] = int(rng());
        assert(fps_compose(a, b, n) == naive(a, b, n));
    }

    // f = 1/(1-x), g = x+x² とすると、合成後の係数列はフィボナッチ数列。
    int n = 4097;
    auto h = fps_compose(std::vector<int>(n, 1), {0, 1, 1}, n);
    assert(h[0] == 1 && h[1] == 1);
    for (int i = 2; i < n; ++i) assert(h[i] == (h[i - 1] + h[i - 2]) % mod);
}
