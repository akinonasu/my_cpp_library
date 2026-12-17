#include "graph/functional_graph_push_sum.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

int main() {
    constexpr long lim = std::numeric_limits<long>::max();
    assert(functional_graph_push_sum<long>({}, {}, lim).empty());
    assert(functional_graph_push_sum<long>({0}, {lim}, 0) == std::vector<long>{0});
    assert(functional_graph_push_sum<long>({0}, {lim}, 1) == std::vector<long>{lim});
    assert(functional_graph_push_sum<long>({0}, {-1}, lim) == std::vector<long>{-lim});
    assert(functional_graph_push_sum<long>({1, 1, 0}, {5, 1, 2}, 3) == std::vector<long>({7, 15, 2}));

    // 頂点 0 の量は 1 回移動後から 1, 2 を交互に訪問する。
    mint half = lim / 2;
    assert(functional_graph_push_sum<mint>({1, 2, 1}, {7, 0, 0}, lim) == std::vector<mint>({7, 7 * half, 7 * half}));

    // 各始点の量を別々に 1 辺ずつ動かし、寄与した頂点に加算する。
    std::mt19937 rng(310);
    for (int trial = 0; trial < 3000; ++trial) {
        int n = 1 + rng() % 20, k = rng() % 130;
        std::vector<int> to(n);
        std::vector<long> initial(n), expected(n);
        for (auto& v : to) v = rng() % n;
        for (auto& x : initial) x = long(rng()) - (1L << 31);
        for (int s = 0; s < n; ++s) {
            int v = s;
            for (int t = 0; t < k; ++t) {
                expected[v] += initial[s];
                v = to[v];
            }
        }
        assert(functional_graph_push_sum(to, initial, k) == expected);
        std::vector<mint> a(initial.begin(), initial.end()), b(expected.begin(), expected.end());
        assert(functional_graph_push_sum(to, a, k) == b);
    }
}
