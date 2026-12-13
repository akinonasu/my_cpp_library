#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

// 最小費用流（逐次最短路法）。容量は非負、単価は負でもよいが、容量が正の辺に負閉路がないこと。
// 頂点数 n と辺数 m は n, 2m が int に収まる範囲で使う。
// 自己ループ・多重辺も可。辺追加は最初の flow 前のみ。続けて流すときは同じ s, t を指定する。
// 構築・保持空間 O(n+m)、add_edge は償却 O(1)、get_edge は O(1)、edges は O(m)。
// flow は増加路を k 回使うと O((k+1)(n+m log(m+2)))、追加空間 O(n+m)。
// 初回は負の単価があると Bellman-Ford にさらに O(nm)。非負なら初期化は O(m)。
struct MinCostFlow {
    struct Edge {
        int from, to;
        long cap, flow, cost;
    };

    explicit MinCostFlow(int n) : g_(n), potential_(n) { assert(n >= 0); }

    // 隣接リストの要素は {行き先, 容量, 単価}。
    explicit MinCostFlow(const std::vector<std::vector<std::tuple<int, long, long>>>& g)
        : MinCostFlow(int(g.size())) {
        for (int u = 0; u < int(g.size()); ++u)
            for (auto [v, cap, cost] : g[u]) add_edge(u, v, cap, cost);
    }

    // 有向辺を追加し、追加順の辺 ID を返す。
    int add_edge(int from, int to, long cap, long cost) {
        assert(0 <= from && from < int(g_.size()) && 0 <= to && to < int(g_.size()));
        assert(cap >= 0 && source_ == -1);
        int i = int(arcs_.size());
        g_[from].push_back(i);
        g_[to].push_back(i + 1);
        arcs_.push_back({to, cap, cost});
        arcs_.push_back({from, 0, -Wide(cost)});
        return i / 2;
    }

    Edge get_edge(int id) const {
        assert(0 <= id && id < int(arcs_.size()) / 2);
        const auto& e = arcs_[2 * id];
        const auto& rev = arcs_[2 * id + 1];
        return {rev.to, e.to, e.cap + rev.cap, rev.cap, long(e.cost)};
    }

    std::vector<Edge> edges() const {
        std::vector<Edge> res;
        res.reserve(arcs_.size() / 2);
        for (int i = 0; i < int(arcs_.size()) / 2; ++i) res.push_back(get_edge(i));
        return res;
    }

    // {limit 以下で追加できた最大流量, その最小追加費用}。流せなければ {0, 0}。
    // 1 回の呼び出し内で、費用の積・累積は __int128_t、返す費用は long に収まること。
    std::pair<long, long> flow(int s, int t, long limit = std::numeric_limits<long>::max()) {
        int n = int(g_.size());
        assert(0 <= s && s < n && 0 <= t && t < n && s != t && limit >= 0);
        if (source_ == -1) {
            source_ = s;
            sink_ = t;
            init_potential();
        }
        assert(s == source_ && t == sink_);
        constexpr Wide inf = Wide(1) << 120;
        std::vector<Wide> dist(n);
        std::vector<int> prev(n);
        long sent = 0;
        Wide cost = 0;
        while (sent < limit) {
            std::fill(dist.begin(), dist.end(), inf);
            dist[s] = 0;
            using State = std::pair<Wide, int>;
            std::priority_queue<State, std::vector<State>, std::greater<>> que;
            que.emplace(0, s);
            while (!que.empty()) {
                auto [d, v] = que.top();
                que.pop();
                if (d != dist[v]) continue;
                for (int i : g_[v]) {
                    const auto& e = arcs_[i];
                    if (e.cap == 0) continue;
                    Wide nd = d + e.cost + potential_[v] - potential_[e.to];
                    if (nd >= dist[e.to]) continue;
                    dist[e.to] = nd;
                    prev[e.to] = i;
                    que.emplace(nd, e.to);
                }
            }
            if (dist[t] == inf) break;
            for (int v = 0; v < n; ++v)
                if (dist[v] != inf) potential_[v] += dist[v];

            long add = limit - sent;
            for (int v = t; v != s; v = arcs_[prev[v] ^ 1].to)
                add = std::min(add, arcs_[prev[v]].cap);
            for (int v = t; v != s; v = arcs_[prev[v] ^ 1].to) {
                arcs_[prev[v]].cap -= add;
                arcs_[prev[v] ^ 1].cap += add;
            }
            sent += add;
            cost += add * (potential_[t] - potential_[s]);
        }
        assert(std::numeric_limits<long>::min() <= cost && cost <= std::numeric_limits<long>::max());
        return {sent, long(cost)};
    }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < int(arcs_.size()) / 2; ++i) {
            auto [u, v, cap, sent, cost] = get_edge(i);
            std::cerr << u << " -> " << v << ' ' << sent << '/' << cap << " cost=" << cost << '\n';
        }
#endif
    }

private:
    using Wide = __int128_t;
    struct Arc {
        int to;
        long cap;
        Wide cost;
    };
    std::vector<Arc> arcs_;
    std::vector<std::vector<int>> g_;
    std::vector<Wide> potential_;
    int source_ = -1, sink_ = -1;

    // 仮想始点から全頂点へ単価 0 の辺を張り、各辺の換算コストを非負にする。
    void init_potential() {
        int n = int(g_.size());
        for (int k = 0; k < n; ++k) {
            bool changed = false;
            for (int i = 0; i < int(arcs_.size()); i += 2) {
                const auto& e = arcs_[i];
                Wide nd = potential_[arcs_[i ^ 1].to] + e.cost;
                if (e.cap == 0 || nd >= potential_[e.to]) continue;
                potential_[e.to] = nd;
                changed = true;
            }
            if (!changed) break;
            assert(k + 1 < n);  // n 回目にも更新があれば負閉路
        }
    }
};
