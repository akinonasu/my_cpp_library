#include "math/polynomial/polynomial_inverse.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

namespace {
using Poly = std::vector<int>;
constexpr int mod = 998244353;

int norm(long x) {
    x %= mod;
    return int(x < 0 ? x + mod : x);
}

void trim(Poly& a) {
    while (!a.empty() && !a.back()) a.pop_back();
}

// 筆算による剰余。ライブラリの畳み込みや多項式除算は使わない。
Poly remainder(Poly a, const Poly& b) {
    long inv = 1, x = b.back();
    for (int e = mod - 2; e; e >>= 1, x = x * x % mod)
        if (e & 1) inv = inv * x % mod;
    while (a.size() >= b.size()) {
        int k = int(a.size() - b.size());
        int c = norm(a.back() * inv);
        for (int j = 0; j < int(b.size()); ++j) a[k + j] = norm(a[k + j] - long(c) * b[j]);
        trim(a);
    }
    return a;
}

void check(Poly f, Poly g) {
    auto [ok, h] = polynomial_inverse(f, g);
    for (int& x : f) x = norm(x);
    for (int& x : g) x = norm(x);
    trim(f);
    trim(g);
    if (!ok) {
        assert(h.empty());
        while (!g.empty()) {
            auto r = remainder(std::move(f), g);
            f = std::move(g);
            g = std::move(r);
        }
        assert(f.size() > 1);
        return;
    }
    assert(h.size() < g.size() && (h.empty() || h.back() != 0));
    for (int x : h) assert(0 <= x && x < mod);
    Poly product(f.size() + h.size() + 1);
    product[0] = mod - 1;
    for (int i = 0; i < int(f.size()); ++i)
        for (int j = 0; j < int(h.size()); ++j)
            product[i + j] = norm(product[i + j] + long(f[i]) * h[j]);
    trim(product);
    assert(remainder(product, g).empty());
}
} // namespace

int main() {
    check({}, {1});
    check({}, {1, 1});
    check({0, mod}, {-1, 0});
    check({0, 1}, {-1, 0, 1});
    check({0, 1}, {0, 0, 1});
    check({1, 2, 1}, {1, 1});
    check({INT_MIN, 0, INT_MAX, mod}, {INT_MAX, INT_MIN, -mod});
    std::mt19937 rng(8254);
    auto random_poly = [&](int n) {
        Poly a(n);
        for (int& x : a) x = int(rng());
        if (n && !norm(a.back())) a.back() = 1;
        return a;
    };
    for (int i = 0; i < 500; ++i) {
        auto f = random_poly(int(rng() % 50)), g = random_poly(1 + int(rng() % 50));
        if (i % 2) g.push_back(0);
        if (i % 3) f.push_back(mod);
        check(f, g);
    }
    // 再帰の境界、次数差が大きい場合、最後に共通因子 x が残る場合。
    for (int n : {127, 128, 129, 130, 131, 255, 256, 257, 511, 512, 513, 1024}) {
        auto f = random_poly(n - 1), g = random_poly(n);
        check(f, g);
        check(g, random_poly(n / 3));
        check(random_poly(n / 2 + 1), g);
        f[0] = g[0] = 0;
        check(f, g);
    }
}
