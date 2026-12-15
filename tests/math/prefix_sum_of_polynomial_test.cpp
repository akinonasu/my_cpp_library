#include "math/polynomial/prefix_sum_of_polynomial.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>
#include "math/modint.hpp"
#include "math/modint_fast.hpp"

int main() {
    assert(prefix_sum_of_polynomial({}) == std::vector<int>{0});
    assert((prefix_sum_of_polynomial({-1}) == std::vector<int>{0, 998244352}));
    assert((prefix_sum_of_polynomial({1, 3, 3, 0}) == std::vector<int>{0, 0, 0, 1, 0}));
    assert(prefix_sum_of_polynomial(std::vector<int>(65)) == std::vector<int>(66));

    // 次数 n 以下の答えを n+1 個以上の点で直接の累積和と比べる。
    auto eval = [](const auto& p, int x) {
        mint y = 0;
        for (int i = int(p.size()) - 1; i >= 0; --i) y = y * x + p[i];
        return y;
    };
    std::mt19937 rng(1234567);
    for (int n : {1, 2, 3, 15, 16, 17, 31, 32, 33, 63, 64, 65, 127, 128, 129}) {
        for (int t = 0; t < 8; ++t) {
            std::vector<int> f(n);
            for (int& x : f) x = int(rng());
            auto g = prefix_sum_of_polynomial(f);
            assert(int(g.size()) == n + 1);
            for (int x : g) assert(0 <= x && x < 998244353);
            mint sum = 0;
            for (int k = 0; k <= n + 1; ++k) {
                assert(eval(g, k) == sum);
                sum += eval(f, k);
            }
        }
    }

    std::vector<long> f = {LONG_MIN, LONG_MAX, -1};
    auto g = prefix_sum_of_polynomial(f);
    auto normal = prefix_sum_of_polynomial(std::vector<mint>(f.begin(), f.end()));
    auto fast = prefix_sum_of_polynomial(std::vector<fps_mint>(f.begin(), f.end()));
    mint sum = 0;
    for (int i = 0; i < 4; ++i) {
        assert(eval(g, i) == sum);
        sum += eval(f, i);
        assert(g[i] == long(normal[i].val()) && g[i] == long(fast[i].val()));
    }
}
