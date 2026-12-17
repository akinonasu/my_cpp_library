#include "graph/rank_one_bipartite_flow.hpp"
#include "graph/max_flow.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

// 小さいグラフでは全辺を張った通常の最大流と照合する。
void check(const std::vector<long>& a, const std::vector<long>& b, const std::vector<long>& u, const std::vector<long>& v) {
    int n = int(a.size()), m = int(b.size()), s = n + m, t = s + 1;
    MaxFlow flow(t + 1);
    for (int i = 0; i < n; ++i) {
        flow.add_edge(s, i, a[i]);
        for (int j = 0; j < m; ++j) {
            // 中間容量は両端の容量で切り詰めてもよい。
            long cap = long(std::min<__int128_t>(std::min(a[i], b[j]), __int128_t(u[i]) * v[j]));
            flow.add_edge(i, n + j, cap);
        }
    }
    for (int j = 0; j < m; ++j) flow.add_edge(n + j, t, b[j]);
    long expected = flow.flow(s, t);
    assert(rank_one_bipartite_flow(a, b, u, v) == expected);
    assert(rank_one_bipartite_flow(b, a, v, u) == expected);
}

int main() {
    constexpr long lim = std::numeric_limits<long>::max();
    check({}, {}, {}, {});
    check({}, {lim}, {}, {lim});
    check({lim, lim}, {lim}, {0, 1}, {lim});
    check({lim, lim}, {lim}, {lim, lim}, {lim});
    check({lim}, {lim}, {lim - 1}, {1});
    check({lim}, {lim}, {lim / 2 + 1}, {2});
    check({3, 4, 4}, {5, 3, 7}, {3, 2, 4}, {1, 1, 2});
    // 積・係数の累積和・流量が全て long を超える。
    std::vector<long> large(5, lim);
    assert(rank_one_bipartite_flow(large, large, large, large) == __int128_t(5) * lim);

    // 2 × 2 で四つの入力配列の各要素が 0, 1, 2 の全通り。
    for (int code = 0; code < 6561; ++code) {
        int x = code;
        std::vector<long> a(2), b(2), u(2), v(2);
        for (auto* row : {&a, &b, &u, &v}) {
            for (auto& y : *row) {
                y = x % 3;
                x /= 3;
            }
        }
        check(a, b, u, v);
    }

    std::mt19937 rng(332);
    for (int trial = 0; trial < 3000; ++trial) {
        int n = rng() % 9, m = rng() % 9;
        std::vector<long> a(n), b(m), u(n), v(m);
        for (auto& x : a) x = rng() % 100;
        for (auto& x : b) x = rng() % 100;
        for (auto& x : u) x = rng() % 9;
        for (auto& x : v) x = rng() % 9;
        check(a, b, u, v);
    }
}
