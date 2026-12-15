#include <algorithm>
#include <cassert>
#include <random>
#include <vector>
#include "math/polynomial/polynomial_root_finding.hpp"

int main() {
    constexpr int p = 998244353;
    assert(polynomial_roots({1}).empty());
    assert(polynomial_roots({-1, 0, p}).empty());
    assert(polynomial_roots({0, 0, 0, 2}) == std::vector<int>{0});
    assert(polynomial_roots({1, 1}) == std::vector<int>{p - 1});
    assert(polynomial_roots({-3, 0, 1}).empty());
    assert((polynomial_roots({0, 4, -4, 1, 0}) == std::vector<int>{0, 2}));

    // 既知の一次因子と、根を持たない (x-a)²-3 を素朴に掛け合わせる。
    std::mt19937 rng(20261215);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> f{int(rng() % (p - 1)) + 1}, expected;
        auto multiply = [&](const std::vector<int>& g) {
            std::vector<int> h(f.size() + g.size() - 1);
            for (int i = 0; i < int(f.size()); ++i) {
                for (int j = 0; j < int(g.size()); ++j) h[i + j] = int((h[i + j] + long(f[i]) * g[j]) % p);
            }
            f.swap(h);
        };
        int n = (t == 0 ? 512 : int(rng() % 30));
        for (int i = 0; i < n; ++i) {
            int a = int(rng() % (t % 2 ? 8 : p));
            if (t && rng() % 3 == 0) {
                multiply({int(long(a) * a % p) - 3, -2 * a, 1});
            } else {
                multiply({-a, 1});
                expected.push_back(a);
            }
        }
        std::sort(expected.begin(), expected.end());
        expected.erase(std::unique(expected.begin(), expected.end()), expected.end());
        assert(polynomial_roots(f) == expected);
    }
}
