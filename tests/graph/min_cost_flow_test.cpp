#include "graph/flow/min_cost_flow.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Input = std::tuple<int, int, long, long>;
using Answer = std::pair<long, long>;

// 各辺の整数流量を全列挙。流量 0 で費用が負になるグラフは対象外。
bool check(int n, const std::vector<Input>& edges) {
    int s = 0, t = n - 1;
    std::vector<long> balance(n);
    std::vector<long> best(2 * edges.size() + 1, LONG_MAX);
    auto dfs = [&](auto& self, int i, long cost) -> void {
        if (i == int(edges.size())) {
            if (balance[t] < 0 || balance[s] != -balance[t]) return;
            for (int v = 1; v < t; ++v)
                if (balance[v]) return;
            best[balance[t]] = std::min(best[balance[t]], cost);
            return;
        }
        auto [u, v, cap, weight] = edges[i];
        for (long f = 0; f <= cap; ++f) {
            balance[u] -= f;
            balance[v] += f;
            self(self, i + 1, cost + weight * f);
            balance[u] += f;
            balance[v] -= f;
        }
    };
    dfs(dfs, 0, 0);
    if (best[0] < 0) return false;
    int max_flow = 0;
    for (int f = 0; f < int(best.size()); ++f)
        if (best[f] != LONG_MAX) max_flow = f;

    MinCostFlow mcf(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v, cap, cost] = edges[i];
        int id = mcf.add_edge(u, v, cap, cost);
        assert(id == i);
    }
    auto whole = mcf;
    assert(whole.flow(s, t) == Answer(max_flow, best[max_flow]));
    assert(mcf.flow(s, t, 0) == Answer(0, 0));
    for (int f = 1; f <= max_flow; ++f) {
        assert(mcf.flow(s, t, 1) == Answer(1, best[f] - best[f - 1]));
        auto actual = mcf.edges();
        assert(actual.size() == edges.size());
        std::fill(balance.begin(), balance.end(), 0);
        long value = 0;
        for (int i = 0; i < int(actual.size()); ++i) {
            auto [u, v, cap, sent, cost] = actual[i];
            assert(Input(u, v, cap, cost) == edges[i]);
            assert(0 <= sent && sent <= cap);
            balance[u] -= sent;
            balance[v] += sent;
            value += sent * cost;
        }
        assert(balance[s] == -f && balance[t] == f && value == best[f]);
        for (int v = 1; v < t; ++v) assert(balance[v] == 0);
    }
    assert(mcf.flow(s, t) == Answer(0, 0));
    return true;
}

int main() {
    assert(MinCostFlow(0).edges().empty());
    assert(MinCostFlow(1).edges().empty());
    MinCostFlow g(std::vector<std::vector<std::tuple<int, long, long>>>{
        {{0, 1, 0}, {1, 2, -3}, {1, 1, 1}}, {{2, 3, 2}}, {}});
    assert(g.flow(0, 2, 2) == Answer(2, -2));
    assert(g.flow(0, 2, 10) == Answer(1, 3));
    assert(g.get_edge(0).flow == 0 && g.get_edge(1).flow == 2);
    g.dump();

    // 2 回目には逆辺 3 -> 1 で最初の割り当てを変更する。
    MinCostFlow matching(6);
    matching.add_edge(0, 1, 1, 0);
    matching.add_edge(0, 2, 1, 0);
    int id = matching.add_edge(1, 3, 1, 0);
    matching.add_edge(1, 4, 1, 2);
    matching.add_edge(2, 3, 1, 1);
    matching.add_edge(3, 5, 1, 0);
    matching.add_edge(4, 5, 1, 0);
    assert(matching.flow(0, 5, 1) == Answer(1, 0));
    assert(matching.get_edge(id).flow == 1);
    assert(matching.flow(0, 5, 1) == Answer(1, 3));
    assert(matching.get_edge(id).flow == 0);

    MinCostFlow extreme(4);
    extreme.add_edge(0, 1, 1, LONG_MAX);
    extreme.add_edge(1, 2, 1, LONG_MAX);
    extreme.add_edge(2, 3, 1, LONG_MIN);
    extreme.add_edge(0, 0, 0, LONG_MIN);
    assert(extreme.flow(0, 3) == Answer(1, LONG_MAX - 1));
    MinCostFlow big(2);
    big.add_edge(0, 1, LONG_MAX, 1);
    assert(big.flow(0, 1) == Answer(LONG_MAX, LONG_MAX));
    MinCostFlow cancel(2);
    cancel.add_edge(0, 1, 2, LONG_MIN);
    cancel.add_edge(0, 1, 2, LONG_MAX);
    assert(cancel.flow(0, 1) == Answer(4, -2));

    // 3 頂点の異なる頂点間の各辺を「なし、または単価 -1, 0, 1, 2」から選ぶ。
    int valid = 0;
    for (int mask = 0; mask < 15625; ++mask) {
        int x = mask;
        std::vector<Input> edges;
        for (int u = 0; u < 3; ++u) {
            for (int v = 0; v < 3; ++v) {
                if (u == v) continue;
                if (x % 5) edges.emplace_back(u, v, 1, x % 5 - 2);
                x /= 5;
            }
        }
        valid += check(3, edges);
    }
    assert(valid == 9820);
    std::mt19937 rng(20261213);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 2 + int(rng() % 5), m = int(rng() % 9);
        std::vector<int> p(n);
        for (int& x : p) x = int(rng() % 17);
        std::vector<Input> edges;
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            edges.emplace_back(u, v, rng() % 3, int(rng() % 6) + p[v] - p[u]);
        }
        assert(check(n, edges));
    }
}
