#include "algorithm/inverse_permutation.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

void check(const std::vector<int>& p) {
    int n = int(p.size());
    auto inv = inverse_permutation(p);
    assert(inv.size() == p.size());
    for (int i = 0; i < n; ++i) {
        assert(p[inv[i]] == i);
        assert(inv[p[i]] == i);
    }
    assert(inverse_permutation(inv) == p);
}

int main() {
    assert(inverse_permutation({}).empty());
    assert((inverse_permutation({0}) == std::vector{0}));
    assert((inverse_permutation({2, 0, 1}) == std::vector{1, 2, 0}));
    for (int n = 0; n <= 8; ++n) {
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        do {
            check(p);
        } while (std::next_permutation(p.begin(), p.end()));
    }
    std::mt19937 rng(279350);
    for (int test = 0; test < 1000; ++test) {
        int n = rng() % 1000;
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        std::shuffle(p.begin(), p.end(), rng);
        check(p);
    }
    std::vector<int> big(200000);
    std::iota(big.begin(), big.end(), 0);
    std::shuffle(big.begin(), big.end(), rng);
    check(big);
}
