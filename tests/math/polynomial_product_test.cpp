#include "math/polynomial/polynomial_product.hpp"
#include "math/modint.hpp"
#include "math/modint_fast.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<std::vector<long>>& factors) {
    // 先頭から順に二重ループで掛けた結果と比較する。
    std::vector<mint> expected{1};
    std::vector<std::vector<mint>> a;
    std::vector<std::vector<fps_mint>> b;
    for (const auto& f : factors) {
        a.emplace_back(f.begin(), f.end());
        b.emplace_back(f.begin(), f.end());
        if (f.empty()) expected.clear();
        if (expected.empty()) continue;
        std::vector<mint> next(expected.size() + f.size() - 1);
        for (int i = 0; i < int(expected.size()); ++i)
            for (int j = 0; j < int(f.size()); ++j)
                next[i + j] += expected[i] * f[j];
        expected = std::move(next);
    }
    assert(polynomial_product(a) == expected);
    auto result = polynomial_product(factors);
    auto fast = polynomial_product(b);
    assert(result.size() == expected.size() && fast.size() == expected.size());
    for (int i = 0; i < int(expected.size()); ++i) {
        assert(result[i] == long(expected[i].val()));
        assert(fast[i].val() == expected[i].val());
    }
}

int main() {
    assert(polynomial_product({}) == std::vector<int>{1});
    assert(polynomial_product({{}}).empty());
    assert((polynomial_product({{-1, 998244353, 0}}) == std::vector<int>{998244352, 0, 0}));
    assert((polynomial_product({{1, 1}, {1, 2}, {1, 3}}) == std::vector<int>{1, 6, 11, 6}));
    check({});
    check({{1, 2}, {}, {3}});
    check({{LONG_MIN, LONG_MAX, 0}});
    check({{LONG_MAX, LONG_MIN}, {-1}, {0, LONG_MIN, 0}});
    check({{0}, {2, 3}, {1, 2, 3}});
    check({{1, 2}, {2, 3}, std::vector<long>(4097, -1), {-3}, {2}});

    std::mt19937 rng(462473);
    for (int rep = 0; rep < 500; ++rep) {
        std::vector<std::vector<long>> factors(rng() % 16);
        for (auto& f : factors) {
            f.resize(1 + rng() % 16);
            for (long& x : f) x = long(rng()) - (1L << 31);
        }
        check(factors);
    }
    for (int n : {31, 32, 33, 63, 64, 65}) check({std::vector<long>(n, 5), std::vector<long>(n, -3)});

    // (1+x)^n の全係数を二項係数の漸化式で検証する。
    int n = 10000;
    auto binomial = polynomial_product(std::vector<std::vector<int>>(n, {1, 1}));
    assert(int(binomial.size()) == n + 1);
    mint c = 1;
    for (int i = 0; i <= n; ++i) {
        assert(binomial[i] == int(c.val()));
        c = c * (n - i) / (i + 1);
    }
}
