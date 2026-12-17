#include "graph/directed_cycle_periods.hpp"

#include <cassert>
#include <numeric>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 同じ成分の各単純閉路に対し、そこまで往復する歩道と途中で 1 周する歩道を考える。
// どちらも 3n-2 歩以内で、差が閉路長なので、この範囲の歩数を直接調べればよい。
std::vector<int> brute(const Graph& g) {
    int n = int(g.size());
    std::vector<int> periods(n);
    for (int s = 0; s < n; ++s) {
        int reach = 1 << s;
        for (int len = 1; len <= 3 * n - 2; ++len) {
            int next = 0;
            for (int u = 0; u < n; ++u) {
                if ((reach >> u) & 1) {
                    for (int v : g[u]) next |= 1 << v;
                }
            }
            reach = next;
            if ((reach >> s) & 1) periods[s] = std::gcd(periods[s], len);
        }
    }
    return periods;
}

int main() {
    assert(directed_cycle_periods({}).empty());
    assert(directed_cycle_periods({{}}) == std::vector<int>{0});
    assert(directed_cycle_periods({{0, 0}}) == std::vector<int>{1});
    Graph mixed{{1, 1}, {0, 2}, {3}, {4}, {5}, {3}};
    assert(directed_cycle_periods(mixed) == std::vector<int>({2, 2, 0, 3, 3, 3}));

    // 自己ループを許した 4 頂点以下の全有向グラフ。
    for (int n = 1; n <= 4; ++n) {
        for (int mask = 0; mask < (1 << (n * n)); ++mask) {
            Graph g(n);
            for (int u = 0; u < n; ++u) {
                for (int v = 0; v < n; ++v) {
                    if ((mask >> (u * n + v)) & 1) g[u].push_back(v);
                }
            }
            assert(directed_cycle_periods(g) == brute(g));
        }
    }

    // 長い一本道、全頂点を含む閉路、長さの異なる閉路を加えた場合。
    int n = 200000;
    Graph g(n);
    for (int i = 1; i < n; ++i) g[i - 1].push_back(i);
    assert(directed_cycle_periods(g) == std::vector<int>(n, 0));
    g[n - 1].push_back(0);
    assert(directed_cycle_periods(g) == std::vector<int>(n, n));
    g[n - 1].push_back(6);
    assert(directed_cycle_periods(g) == std::vector<int>(n, 2));
}
