#include "math/polynomial/polynomial_division.hpp"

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

void check(const std::vector<int>& f, const std::vector<int>& g) {
    auto [q, r] = polynomial_divmod(f, g);
    // 筆算で上位から 1 項ずつ消す。
    auto a = f, b = g;
    auto trim = [](std::vector<int>& v) {
        while (!v.empty() && v.back() == 0) v.pop_back();
    };
    for (int& x : a) x = norm(x);
    for (int& x : b) x = norm(x);
    trim(a);
    trim(b);
    long inv = 1, base = b.back();
    for (int e = mod - 2; e; e >>= 1, base = base * base % mod)
        if (e & 1) inv = inv * base % mod;
    std::vector<int> expected;
    if (a.size() >= b.size()) expected.resize(a.size() - b.size() + 1);
    while (a.size() >= b.size()) {
        int k = int(a.size() - b.size());
        expected[k] = norm(a.back() * inv);
        for (int j = 0; j < int(b.size()); ++j) a[k + j] = norm(a[k + j] - long(expected[k]) * b[j]);
        a.pop_back();
    }
    trim(a);
    assert(q == expected);
    assert(r == a);
}
} // namespace

int main() {
    check({}, {1});
    check({0, mod, 0}, {-1, 0});
    check({INT_MIN, INT_MAX, 0}, {INT_MIN, 0, mod});
    check({1, 2}, {0, 0, 1});
    check({0, 1, 1}, {1, 1});
    check({-1, 0, 1}, {1, -1});
    check({1, 0, 0, 2}, {0, 1, 0, 0});

    std::mt19937 rng(7129);
    for (int rep = 0; rep < 1200; ++rep) {
        int n = int(rng() % 300), m = 1 + int(rng() % 200);
        std::vector<int> a(n), b(m);
        for (int& v : a) v = int(rng());
        for (int& v : b) v = int(rng());
        if (!norm(b.back())) b.back() = 1;
        if (rep % 2) b.push_back(-mod);
        if (rep % 3) a.push_back(0);
        check(a, b);
    }
}
