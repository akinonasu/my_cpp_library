#include "math/polynomial/formal_power_series.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int p = 998244353;
int norm(long x) {
    x %= p;
    return int(x < 0 ? x + p : x);
}
int pow_mod(int x, int k) {
    int ans = 1;
    for (; k; k >>= 1, x = norm(long(x) * x))
        if (k & 1) ans = norm(long(ans) * x);
    return ans;
}
std::vector<int> product(const std::vector<int>& a, const std::vector<int>& b, int n) {
    std::vector<int> res(n);
    for (int i = 0; i < int(a.size()) && i < n; ++i)
        for (int j = 0; j < int(b.size()) && i + j < n; ++j)
            res[i + j] = norm(res[i + j] + long(a[i]) * b[j]);
    return res;
}
} // namespace

int main() {
    assert(fps_inv({}, 0).empty() && fps_log({}, 0).empty() && fps_exp({}, 0).empty());
    assert(fps_pow({}, 0, 3) == (std::vector<int>{1, 0, 0}));
    assert(fps_pow({0, 1}, LONG_MAX, 16) == std::vector<int>(16));
    assert(fps_pow({-1}, LONG_MAX, 1) == (std::vector<int>{p - 1}));
    assert(fps_sqrt({}, 8).second == std::vector<int>(8));
    assert(!fps_sqrt({0, 1}, 8).first && !fps_sqrt({3}, 8).first);

    std::mt19937 rng(91873);
    for (int rep = 0; rep < 1500; ++rep) {
        int n = 1 + int(rng() % (rep < 300 ? 145 : 38)), m = 1 + int(rng() % (n + 7));
        std::vector<int> a(m), unit(n);
        unit[0] = 1;
        for (int& x : a) x = int(rng() % (2ULL * p + 1)) - p;
        if (!norm(a[0])) a[0] = 1;
        assert(product(a, fps_inv(a, n), n) == unit);

        a[0] = 1 - p;
        auto log = fps_log(a, n);
        auto fast = fps_exp(log, n);
        for (int i = 0; i < n; ++i) assert(fast[i] == (i < m ? norm(a[i]) : 0));

        a[0] = 0;
        std::vector<int> exp(n, 1);
        for (int i = 1; i < n; ++i) {
            int s = 0;
            for (int j = 1; j <= i && j < m; ++j) s = norm(s + long(norm(long(j) * a[j])) * exp[i - j]);
            exp[i] = norm(long(s) * pow_mod(i, p - 2));
        }
        assert(fps_exp(a, n) == exp && fps_log(exp, n) == product(a, {1}, n));

        int k = int(rng() % 7);
        auto power = unit;
        for (int j = 0; j < k; ++j) power = product(power, a, n);
        assert(fps_pow(a, k, n) == power);
        auto square = product(a, a, n);
        auto [ok, root] = fps_sqrt(square, n);
        assert(ok && product(root, root, n) == square);
        auto nz = std::find_if(root.begin(), root.end(), [](int x) { return x != 0; });
        assert(nz == root.end() || *nz <= p / 2);
    }

    int n = 4097;
    std::vector<int> x(n);
    x[1] = 1;
    auto y = fps_exp(x, n);
    assert(fps_log(y, n) == x);
    for (int i = 1; i < n; ++i) assert(norm(long(y[i]) * i) == y[i - 1]);
}
