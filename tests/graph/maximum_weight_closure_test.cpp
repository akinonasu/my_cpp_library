#include "graph/maximum_weight_closure.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <vector>

// 費用の合計は long を超え得る。全ての閉集合を調べ、最大重みと最適解の共通部分を確認する。
void check(const std::vector<std::vector<int>>& g, const std::vector<long>& weight) {
    int n = int(g.size()), common = 0;
    __int128_t best = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        __int128_t sum = 0;
        bool ok = true;
        for (int u = 0; u < n && ok; ++u) {
            if (!(mask >> u & 1)) continue;
            sum += weight[u];
            for (int v : g[u]) {
                if (!(mask >> v & 1)) ok = false;
            }
        }
        if (!ok) continue;
        if (sum > best) {
            best = sum;
            common = mask;
        } else if (sum == best) {
            common &= mask;
        }
    }
    std::vector<int> expected;
    for (int i = 0; i < n; ++i) {
        if (common >> i & 1) expected.push_back(i);
    }
    auto [value, chosen] = maximum_weight_closure(g, weight);
    assert(value == best && chosen == expected);
}

int main() {
    check({}, {});
    check({{}}, {LONG_MIN});
    check({{}}, {LONG_MAX});
    check({{1}, {}}, {LONG_MAX, LONG_MIN});
    check({{1}, {}}, {LONG_MAX, -LONG_MAX});
    check({{1}, {}}, {LONG_MAX, -LONG_MAX + 1});
    check({{1, 2}, {2}, {0}}, {LONG_MAX, LONG_MIN, LONG_MIN});
    check({{1}, {}, {3}, {}}, {LONG_MAX - 1, 0, 1, LONG_MIN});
    check({{2}, {2}, {}}, {6, 7, -10});
    check({{1, 1}, {0}, {3}, {2}}, {4, -2, 6, -6});

    // 4 頂点の全有向単純グラフと重み -1, 0, 1 の全組合せ。
    for (int mask = 0; mask < (1 << 12); ++mask) {
        std::vector<std::vector<int>> g(4);
        int bit = 0;
        for (int u = 0; u < 4; ++u) {
            for (int v = 0; v < 4; ++v) {
                if (u != v && (mask >> bit++ & 1)) g[u].push_back(v);
            }
        }
        for (int code = 0; code < 81; ++code) {
            std::vector<long> weight(4);
            int x = code;
            for (long& w : weight) {
                w = x % 3 - 1;
                x /= 3;
            }
            check(g, weight);
        }
    }

    std::mt19937 rng(326);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = 1 + rng() % 10;
        std::vector<std::vector<int>> g(n);
        std::vector<long> weight(n);
        for (int u = 0; u < n; ++u) {
            weight[u] = (int(rng() % 21) - 10) * 1000000000L;
            for (int j = int(rng() % 4); j > 0; --j) g[u].push_back(rng() % n);
        }
        check(g, weight);
    }
}
