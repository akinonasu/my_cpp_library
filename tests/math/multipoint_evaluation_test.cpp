#include "math/polynomial/multipoint_evaluation.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;
int norm(long x) {
    x %= mod;
    return int(x < 0 ? x + mod : x);
}

std::vector<int> horner(const std::vector<int>& f, const std::vector<int>& x) {
    std::vector<int> y;
    for (int p : x) {
        int s = 0;
        for (int j = int(f.size()) - 1; j >= 0; --j) s = norm(long(s) * p + f[j]);
        y.push_back(s);
    }
    return y;
}
} // namespace

int main() {
    assert(multipoint_evaluation({1, 2}, {}).empty());
    assert(multipoint_evaluation({}, {0, 1}) == std::vector<int>(2, 0));
    assert(polynomial_interpolation({}, {}).empty());
    assert(polynomial_interpolation({0}, {-1}) == std::vector<int>{mod - 1});
    assert((polynomial_interpolation({0, 3, 7}, {6, 6, 6}) == std::vector<int>{6, 0, 0}));

    std::mt19937 rng(981427);
    for (int rep = 0; rep < 600; ++rep) {
        int n = int(rng() % 180), m = int(rng() % 210);
        std::vector<int> x(n), f(m);
        for (int& p : x) p = int(rng() % 11) - 5;
        for (int& a : f) a = int(rng());
        if (n >= 4) x[0] = INT_MIN, x[1] = INT_MAX, x[2] = mod, x[3] = 0;
        if (m >= 2) f[0] = INT_MIN, f[1] = INT_MAX;
        if (rep % 5 == 0) std::fill(x.begin(), x.end(), 0);
        assert(multipoint_evaluation(f, x) == horner(f, x));

        // 相異なる点で直接求めた値から、末尾の 0 を含めて n 項を復元する。
        std::iota(x.begin(), x.end(), -n / 2);
        std::shuffle(x.begin(), x.end(), rng);
        f.resize(n);
        auto y = horner(f, x);
        for (int& v : y) v -= mod;
        for (int& a : f) a = norm(a);
        assert(polynomial_interpolation(x, y) == f);
    }

    std::vector<int> x(4097), f(4097);
    for (int i = 0; i < int(x.size()); ++i) {
        x[i] = norm(long(i) * 1234567);
        f[i] = int(rng() % mod);
    }
    auto y = multipoint_evaluation(f, x);
    assert(polynomial_interpolation(x, y) == f);
}
