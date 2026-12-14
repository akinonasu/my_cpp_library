#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 非再帰 Dinic 法。容量は非負の long。自己ループ・多重辺も可。最大流量は long に収まること。
// 初期化・保持空間 O(n+m)、辺追加は償却 O(1)、flow は O(n^2 m+n)、追加空間 O(n)。
// flow は現在の残余グラフから追加で流した量を返す。続けて流すときは同じ s, t を指定する。
// get_edge は O(1)、edges は O(m)、min_cut は O(n+m)。
struct MaxFlow {
    struct Edge {
        int from, to;
        long cap, flow;
    };

    explicit MaxFlow(int n) : g_(n) { assert(n >= 0); }
    explicit MaxFlow(const std::vector<std::vector<std::pair<int, long>>>& g) : MaxFlow(int(g.size())) {
        for (int u = 0; u < int(g.size()); ++u)
            for (auto [v, cap] : g[u]) add_edge(u, v, cap);
    }

    // 有向辺を追加し、追加順の辺 ID を返す。内部では順辺と逆辺が連続する。
    int add_edge(int from, int to, long cap) {
        assert(0 <= from && from < int(g_.size()) && 0 <= to && to < int(g_.size()));
        assert(cap >= 0);
        int i = int(arcs_.size());
        g_[from].push_back(i);
        g_[to].push_back(i + 1);
        arcs_.push_back({to, cap});
        arcs_.push_back({from, 0});
        return i / 2;
    }

    Edge get_edge(int id) const {
        assert(0 <= id && id < int(arcs_.size()) / 2);
        auto [to, rest] = arcs_[2 * id];
        auto [from, sent] = arcs_[2 * id + 1];
        return {from, to, rest + sent, sent};
    }

    std::vector<Edge> edges() const {
        std::vector<Edge> res;
        res.reserve(arcs_.size() / 2);
        for (int i = 0; i < int(arcs_.size()) / 2; ++i) res.push_back(get_edge(i));
        return res;
    }

    long flow(int s, int t, long limit = std::numeric_limits<long>::max()) {
        int n = int(g_.size());
        assert(0 <= s && s < n && 0 <= t && t < n && s != t && limit >= 0);
        std::vector<int> level(n), next(n), queue, path;
        long total = 0;
        while (total < limit) {
            std::fill(level.begin(), level.end(), -1);
            level[s] = 0;
            queue.assign(1, s);
            for (int i = 0; i < int(queue.size()); ++i) {
                int v = queue[i];
                for (int e : g_[v]) {
                    auto [u, cap] = arcs_[e];
                    if (cap == 0 || level[u] != -1) continue;
                    level[u] = level[v] + 1;
                    queue.push_back(u);
                }
            }
            if (level[t] < 0) break;

            // レベルが 1 増える辺だけをたどり、行き止まりでは親の次の辺に進む。
            std::fill(next.begin(), next.end(), 0);
            int v = s;
            while (total < limit) {
                if (v == t) {
                    long add = limit - total;
                    for (int e : path) add = std::min(add, arcs_[e].cap);
                    for (int e : path) {
                        arcs_[e].cap -= add;
                        arcs_[e ^ 1].cap += add;
                    }
                    total += add;
                    path.clear();
                    v = s;
                    continue;
                }
                int& i = next[v];
                while (i < int(g_[v].size())) {
                    auto [u, cap] = arcs_[g_[v][i]];
                    if (cap > 0 && level[u] == level[v] + 1) break;
                    ++i;
                }
                if (i < int(g_[v].size())) {
                    int e = g_[v][i];
                    path.push_back(e);
                    v = arcs_[e].to;
                } else {
                    if (path.empty()) break;
                    v = arcs_[path.back() ^ 1].to;
                    path.pop_back();
                    ++next[v];
                }
            }
        }
        return total;
    }

    // 残余グラフで s から到達できる頂点。最大流まで流した後なら最小カットの s 側。
    std::vector<bool> min_cut(int s) const {
        assert(0 <= s && s < int(g_.size()));
        std::vector<bool> seen(g_.size());
        std::vector<int> stack{s};
        seen[s] = true;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int e : g_[v]) {
                auto [u, cap] = arcs_[e];
                if (cap == 0 || seen[u]) continue;
                seen[u] = true;
                stack.push_back(u);
            }
        }
        return seen;
    }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < int(arcs_.size()) / 2; ++i) {
            auto [u, v, cap, sent] = get_edge(i);
            std::cerr << u << " -> " << v << ' ' << sent << '/' << cap << '\n';
        }
#endif
    }

private:
    struct Arc {
        int to;
        long cap;
    };
    std::vector<Arc> arcs_;
    std::vector<std::vector<int>> g_;
};
