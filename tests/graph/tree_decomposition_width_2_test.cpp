#include "graph/tree_decomposition_width_2.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 小さい単純グラフ用。互いに辺で接する 4 つの素な連結集合があれば K4 マイナーを持つ。
int brute_width(const Graph& g) {
    int n = int(g.size()), m = 0;
    unsigned all = (1u << n) - 1;
    std::vector<unsigned> adj(n), neighbors(all + 1);
    for (int v = 0; v < n; ++v) {
        m += int(g[v].size());
        for (int u : g[v]) adj[v] |= 1u << u;
    }
    if (!m) return 0;
    for (unsigned s = 1; s <= all; ++s) neighbors[s] = neighbors[s & (s - 1)] | adj[std::countr_zero(s)];
    auto component = [&](unsigned s) {
        unsigned seen = s & -s;
        while ((neighbors[seen] & s & ~seen) != 0) seen |= neighbors[seen] & s;
        return seen;
    };
    int components = 0;
    for (unsigned s = all; s; s ^= component(s)) ++components;
    if (m / 2 == n - components) return 1;

    std::vector<char> connected(all + 1);
    for (unsigned s = 1; s <= all; ++s) connected[s] = component(s) == s;
    std::array<unsigned, 4> parts{};
    auto has_minor = [&](auto& self, unsigned unused, int k) -> bool {
        if (k == 4) return true;
        if (std::popcount(unused) < 4 - k) return false;
        for (unsigned s = unused; s; s = (s - 1) & unused) {
            if (!connected[s] || (k && parts[k - 1] >= s)) continue;
            bool ok = true;
            for (int j = 0; j < k; ++j)
                if (!(parts[j] & neighbors[s])) ok = false;
            if (!ok) continue;
            parts[k] = s;
            if (self(self, unused ^ s, k + 1)) return true;
        }
        return false;
    };
    return has_minor(has_minor, all, 0) ? -1 : 2;
}

void check(const Graph& g, int expected) {
    int n = int(g.size());
    auto [width, bags, parent] = tree_decomposition_width_2(g);
    assert(width == expected);
    if (width == -1 || n == 0) {
        assert(bags.empty() && parent.empty());
        return;
    }
    assert(int(bags.size()) == n && int(parent.size()) == n && parent.back() == -1);
    std::vector<std::vector<int>> contains(n);
    std::vector<int> tops(n), last(n, -1), covered(n, -1);
    int largest = 0;
    for (int i = 0; i < n; ++i) {
        assert(!bags[i].empty());
        largest = std::max(largest, int(bags[i].size()));
        int p = parent[i];
        if (i + 1 < n) assert(i < p && p < n);
        for (int v : bags[i]) {
            assert(0 <= v && v < n && last[v] != i);
            last[v] = i;
            contains[v].push_back(i);
            if (p == -1 || std::find(bags[p].begin(), bags[p].end(), v) == bags[p].end()) ++tops[v];
        }
    }
    assert(largest == width + 1);
    for (int v = 0; v < n; ++v) {
        // v を含むバッグが誘導する森に、根がちょうど 1 つあることと全辺の被覆を確認する。
        assert(tops[v] == 1);
        for (int i : contains[v])
            for (int u : bags[i]) covered[u] = v;
        for (int u : g[v]) assert(covered[u] == v);
    }
}

int main() {
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int bit = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = u + 1; v < n; ++v) {
                    if ((mask >> bit++) & 1) add_edge(g, u, v);
                }
            }
            check(g, brute_width(g));
        }
    }
    std::mt19937 rng(20261215);
    for (int rep = 0; rep < 400; ++rep) {
        int n = 7 + int(rng() % 3);
        Graph g(n);
        unsigned prob = rng() % 100;
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v)
                if (rng() % 100 < prob) add_edge(g, u, v);
        int expected = brute_width(g);
        for (int u = 0; u < n; ++u) {
            if (!g[u].empty()) add_edge(g, u, g[u][0]);
            add_edge(g, u, u);
            std::shuffle(g[u].begin(), g[u].end(), rng);
        }
        check(g, expected);
    }

    // K4 の全辺を細分すると最小次数は 2 だが、木幅は 3 のまま。
    Graph subdivided(10);
    int w = 4;
    for (int u = 0; u < 4; ++u) {
        for (int v = u + 1; v < 4; ++v) {
            add_edge(subdivided, u, w);
            add_edge(subdivided, v, w++);
        }
    }
    check(subdivided, -1);

    constexpr int n = 100000;
    Graph fan(n);
    for (int v = 1; v < n; ++v) add_edge(fan, 0, v);
    for (int v = 2; v < n; ++v) add_edge(fan, v - 1, v);
    check(fan, 2);
}
