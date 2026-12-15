#include "math/polynomial/newton_basis.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

// (x-p[i]) で順に組立除法を行い、余りを 1 個ずつ取り出す。
std::vector<int> slow(std::vector<int> f, const std::vector<int>& p) {
    constexpr int mod = 998244353;
    std::vector<int> b;
    for (int x : p) {
        for (int j = int(f.size()) - 1; j > 0; --j) f[j - 1] = int((f[j - 1] + long(x) * f[j]) % mod);
        b.push_back((f[0] % mod + mod) % mod);
        f.erase(f.begin());
    }
    return b;
}

int main() {
    assert(monomial_to_newton({}, {}).empty());
    assert((monomial_to_newton({1, 2, 3}, {1, 2, 0}) == std::vector{6, 11, 3}));
    assert((monomial_to_newton({0, 0, 1, 0}, {2, 2, 2, 2}) == std::vector{4, 4, 1, 0}));
    std::mt19937 gen(20261215);
    std::uniform_int_distribution<int> dist(INT_MIN, INT_MAX);
    for (int n : {1, 2, 3, 7, 8, 9, 31, 32, 33, 63, 64, 65, 127, 128, 129, 255, 256, 257, 1025}) {
        for (int t = 0; t < 20; ++t) {
            std::vector<int> f(n), p(n);
            for (int& x : f) x = dist(gen);
            for (int& x : p) x = t % 2 ? dist(gen) : int(gen() % 5) - 2;
            if (t == 0) f.assign(n, 0);
            if (t == 1) p.assign(n, INT_MIN);
            if (t == 2) f[0] = INT_MAX;
            if (t == 3) f[n - 1] = 0;
            auto b = monomial_to_newton(f, p);
            assert(b == slow(f, p));
            p[n - 1] = ~p[n - 1];
            assert(monomial_to_newton(f, p) == b);
        }
    }
}
