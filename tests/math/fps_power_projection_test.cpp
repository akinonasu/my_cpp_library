#include "math/polynomial/fps_power_projection.hpp"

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

// g に f を 1 回ずつ掛け、各段階で n 次の係数を記録する。
std::vector<int> naive(const std::vector<int>& f, const std::vector<int>& g, int n) {
    std::vector<int> p(n + 1), ans(n + 1);
    for (int j = 0; j <= n && j < int(g.size()); ++j) p[j] = norm(g[j]);
    ans[0] = p[n];
    for (int i = 1; i <= n; ++i) {
        std::vector<int> q(n + 1);
        for (int j = 0; j <= n; ++j)
            for (int k = 0; j + k <= n && k < int(f.size()); ++k) q[j + k] = norm(q[j + k] + long(f[k]) * p[j]);
        p.swap(q);
        ans[i] = p[n];
    }
    return ans;
}
} // namespace

int main() {
    assert(fps_power_projection({}, {}, 0) == std::vector<int>{0});
    assert(fps_power_projection({5}, {-1}, 0) == std::vector<int>{mod - 1});
    assert(fps_power_projection({}, {2, 3, 4}, 2) == std::vector<int>({4, 0, 0}));
    assert(fps_power_projection({1, 2, 3}, {}, 5) == std::vector<int>(6));
    assert(fps_power_projection({0, 1, 1}, {1, 2, 3, 4}, 3) == std::vector<int>({4, 5, 4, 1}));
    assert(fps_power_projection({1, 1}, {1, 2, 3, 4}, 3) == std::vector<int>({4, 7, 12, 20}));
    std::mt19937 rng(194325);
    for (int t = 0; t < 600; ++t) {
        int n = int(rng() % 80);
        std::vector<int> f(rng() % (n + 6)), g(rng() % (n + 6));
        for (int& x : f) x = int(rng());
        for (int& x : g) x = int(rng());
        if (!f.empty() && t % 2) f[0] = t % 3 ? 0 : -mod;
        if (!f.empty() && t % 7 == 0) f[0] = INT_MIN;
        if (f.size() > 1 && t % 5 == 0) f[1] = INT_MIN;
        if (!g.empty() && t % 4 == 0) g.back() = INT_MAX;
        assert(fps_power_projection(f, g, n) == naive(f, g, n));
    }

    // f = x/(1-x), g = 1/(1-x) なら [x^n] g f^i = C(n,i)。
    int n = 4096;
    std::vector<int> f(n + 1, 1), g = f;
    f[0] = 0;
    auto h = fps_power_projection(f, g, n);
    assert(h[0] == 1);
    for (int i = 1; i <= n; ++i) assert(norm(long(i) * h[i]) == norm(long(n - i + 1) * h[i - 1]));
}
