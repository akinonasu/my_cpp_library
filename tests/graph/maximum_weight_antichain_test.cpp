#include "graph/maximum_weight_antichain.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 小さい DAG は推移閉包を明示的に作り、全ての部分集合から最適値を求める。
void check(const Graph& g, const std::vector<long>& weight) {
    int n = int(g.size());
    std::vector<int> reach(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) reach[u] |= 1 << v;
    }
    for (int k = 0; k < n; ++k) {
        for (int u = 0; u < n; ++u) {
            if ((reach[u] >> k) & 1) reach[u] |= reach[k];
        }
    }

    long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long sum = 0;
        bool valid = true;
        for (int u = 0; u < n; ++u) {
            if (!((mask >> u) & 1)) continue;
            if (reach[u] & mask) valid = false;
            sum += weight[u];
        }
        if (valid) best = std::max(best, sum);
    }

    auto [value, chosen] = maximum_weight_antichain(g, weight);
    int mask = 0, prev = -1;
    long sum = 0;
    for (int u : chosen) {
        assert(prev < u && u < n);
        prev = u;
        mask |= 1 << u;
        sum += weight[u];
    }
    for (int u : chosen) assert(!(reach[u] & mask));
    assert(sum == value && value == best);
}

int main() {
    constexpr long lim = std::numeric_limits<long>::max();
    check({}, {});
    check({{}}, {lim});
    check({{1, 1}, {2}, {}}, {lim / 2, 0, lim / 2 + 1});
    check({{}, {}, {}}, {1, lim - 2, 1});
    check({{1, 2}, {3}, {3}, {}}, {0, 0, 0, 0});

    // 頂点番号順の DAG 全てと各頂点の重み 0, 1, 2 の全組合せ。
    for (int mask = 0; mask < (1 << 6); ++mask) {
        Graph g(4);
        int bit = 0;
        for (int i = 0; i < 4; ++i) {
            for (int j = i + 1; j < 4; ++j) {
                if ((mask >> bit) & 1) g[i].push_back(j);
                ++bit;
            }
        }
        for (int code = 0; code < 81; ++code) {
            int x = code;
            std::vector<long> w(4);
            for (auto& a : w) {
                a = x % 3;
                x /= 3;
            }
            check(g, w);
        }
    }

    std::mt19937 rng(354);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = 1 + int(rng() % 10);
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::shuffle(order.begin(), order.end(), rng);
        Graph g(n);
        std::vector<long> w(n);
        for (int i = 0; i < n; ++i) {
            w[i] = rng() % 8;
            for (int j = i + 1; j < n; ++j) {
                if (rng() % 3 == 0) g[order[i]].push_back(order[j]);
            }
        }
        check(g, w);
    }

    // 重み 0 の長い鎖を経由しても両端を同時に選べない。
    int n = 20000;
    Graph g(n);
    for (int i = 1; i < n; ++i) g[i - 1].push_back(i);
    std::vector<long> w(n);
    w[0] = 5;
    w[n - 1] = 7;
    auto [value, chosen] = maximum_weight_antichain(g, w);
    assert(value == 7 && chosen == std::vector<int>{n - 1});
}
