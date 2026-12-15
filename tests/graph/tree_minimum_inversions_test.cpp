#include "graph/tree_minimum_inversions.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

long check(const std::vector<int>& parent, const std::vector<long>& c, const std::vector<long>& d) {
    auto [cost, order] = tree_minimum_inversions(parent, c, d);
    int n = int(parent.size());
    assert(int(order.size()) == n);
    std::vector<bool> seen(n);
    long total = 0, sum = 0;
    for (int i : order) {
        assert(0 <= i && i < n && !seen[i]);
        assert(parent[i] == -1 || seen[parent[i]]);
        seen[i] = true;
        total += c[i] * sum;
        sum += d[i];
    }
    assert(total == cost);
    return cost;
}

// 先頭に使った頂点集合ごとの DP。親が既にある頂点だけを末尾に加える。
long brute(const std::vector<int>& parent, const std::vector<long>& c, const std::vector<long>& d) {
    int n = int(parent.size());
    std::vector<long> dp(1 << n, -1);
    dp[0] = 0;
    for (int s = 0; s < (1 << n); ++s) {
        if (dp[s] == -1) continue;
        long sum = 0;
        for (int v = 0; v < n; ++v) {
            if (s >> v & 1) sum += d[v];
        }
        for (int v = 0; v < n; ++v) {
            if ((s >> v & 1) || (parent[v] != -1 && !(s >> parent[v] & 1))) continue;
            long& x = dp[s | (1 << v)];
            if (x == -1 || x > dp[s] + c[v] * sum) x = dp[s] + c[v] * sum;
        }
    }
    return dp.back();
}

int main() {
    assert(check({}, {}, {}) == 0);
    assert(check({-1}, {1}, {1}) == 0);
    assert(check({-1, 0, 0, 1}, {0, 0, 1, 10}, {0, 2, 1, 0}) == 22);
    // 最小値は 1 だが、比の比較で使う積は long を超える。
    assert(check({-1, 0, 0}, {0, 4'000'000'000L, 1}, {0, 1, 4'000'000'000L}) == 1);
    std::mt19937 rng(42);
    for (int n = 1; n <= 11; ++n) {
        std::vector<int> p(n), id(n);
        std::vector<long> c(n), d(n);
        std::iota(id.begin(), id.end(), 0);
        for (int rep = 0; rep < 300; ++rep) {
            std::shuffle(id.begin(), id.end(), rng);
            p[id[0]] = -1;
            for (int i = 1; i < n; ++i) p[id[i]] = id[rng() % i];
            for (long& x : c) x = rng() % (rep % 2 ? 2 : 10);
            for (long& x : d) x = rng() % (rep % 2 ? 2 : 10);
            assert(check(p, c, d) == brute(p, c, d));
        }
    }

    int n = 200'000;
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), -1);
    std::vector<long> c(n, 1), d(n, 1);
    assert(check(p, c, d) == long(n) * (n - 1) / 2);
    std::fill(p.begin() + 1, p.end(), 0);
    std::fill(c.begin(), c.end(), 0);
    std::fill(d.begin(), d.end(), 0);
    assert(check(p, c, d) == 0);
}
