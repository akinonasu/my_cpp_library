#include "math/permutation_group_order.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "math/modint.hpp"

using Perm = std::vector<int>;

Perm identity(int n) {
    Perm p(n);
    std::iota(p.begin(), p.end(), 0);
    return p;
}

// 小さい置換群は恒等置換から生成元を掛け続け、到達できる置換を直接数える。
int brute(int n, const std::vector<Perm>& generators) {
    std::set<Perm> seen{identity(n)};
    std::vector<Perm> queue{identity(n)};
    for (int i = 0; i < int(queue.size()); ++i) {
        for (const auto& g : generators) {
            Perm p(n);
            for (int j = 0; j < n; ++j) p[j] = g[queue[i][j]];
            if (seen.insert(p).second) queue.push_back(p);
        }
    }
    return int(seen.size());
}

int main() {
    assert(permutation_group_order<int>(0, {}) == 1);
    assert(permutation_group_order<int>(5, {}) == 1);
    assert(permutation_group_order<int>(1, {{0}, {0}}) == 1);
    // 2 個の互換を独立に選べるか、同時にしか適用できないかで位数が変わる。
    assert(permutation_group_order<int>(4, {{1, 0, 3, 2}}) == 2);
    assert(permutation_group_order<int>(4, {{1, 0, 2, 3}, {0, 1, 3, 2}}) == 4);
    Perm a = identity(4);
    do {
        Perm b = identity(4);
        do {
            assert(permutation_group_order<int>(4, {a, b}) == brute(4, {a, b}));
        } while (std::next_permutation(b.begin(), b.end()));
    } while (std::next_permutation(a.begin(), a.end()));
    std::mt19937 rng(247937);
    for (int n = 1; n <= 7; ++n) {
        for (int t = 0; t < 60; ++t) {
            std::vector<Perm> g(rng() % 6, identity(n));
            for (auto& p : g) std::shuffle(p.begin(), p.end(), rng);
            assert(permutation_group_order<int>(n, g) == brute(n, g));
        }
    }
    // 対称群、交代群、二面体群。50! は 64 ビットに収まらないので法を指定する。
    constexpr int n = 50;
    Perm cycle = identity(n), swap = identity(n), flip = identity(n);
    std::rotate(cycle.begin(), cycle.begin() + 1, cycle.end());
    std::swap(swap[0], swap[1]);
    std::reverse(flip.begin(), flip.end());
    assert(permutation_group_order<int>(n, {cycle, flip}) == 2 * n);
    mint fact = 1;
    for (int i = 1; i <= n; ++i) fact *= i;
    assert(permutation_group_order<mint>(n, {cycle, swap}) == fact);
    std::vector<Perm> alternating;
    for (int i = 2; i < n; ++i) {
        Perm p = swap;
        std::swap(p[1], p[i]);
        alternating.push_back(p);
    }
    assert(permutation_group_order<mint>(n, alternating) * 2 == fact);
}
