#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <queue>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

#if __has_include("../components/RadixHeap.hpp")
#include "../components/RadixHeap.hpp"
#endif

// 非負重みの単一・複数始点最短路。有限の最短距離は inf 未満とする。辺追加後に build を呼ぶ。
// 初期化 O(n+m)、辺追加は償却 O(1)。始点数 k として二分ヒープの build は O(k+(n+m) log(n+m+2))。
// 整数で RadixHeap が使える場合はキーのビット数を B として O(k+(n+m)B)。空間 O(n+m)。
// 距離・到達判定 O(1)、全距離取得 O(n)、経路復元は経路長に比例。到達不能なら復元結果は空。
// dist / prev_vertex / prev_edge を直接読む場合も、最後の辺追加後に build が必要。
template <class T = long>
struct Dijkstra {
    struct Edge {
        int to;
        T cost;
        int id;  // 辺番号（必要に応じて経路復元等で使用）
    };

    int n;
    T inf;
    std::vector<std::vector<Edge>> g;
    std::vector<T> dist;
    std::vector<int> prev_vertex;  // 経路復元用の直前頂点
    std::vector<int> prev_edge;    // 経路復元用の直前辺ID

    static constexpr T default_inf() {
        if constexpr (std::is_floating_point_v<T>) {
            return std::numeric_limits<T>::infinity();
        } else {
            return std::numeric_limits<T>::max();
        }
    }

    explicit Dijkstra(int n, T inf = default_inf()) : n(n), inf(inf), g(n), dist(n, inf), prev_vertex(n, -1), prev_edge(n, -1) {
        assert(n >= 0);
        assert(inf > 0);
    }

    explicit Dijkstra(const std::vector<std::vector<std::pair<int, T>>>& graph, T inf = default_inf())
        : Dijkstra(int(graph.size()), inf) {
        for (int u = 0; u < n; ++u) {
            g[u].reserve(graph[u].size());
            for (auto [v, cost] : graph[u]) add_edge(u, v, cost);
        }
    }

    // 有向辺の追加 (id: 辺番号を持たせたい場合に指定)
    void add_edge(int from, int to, T cost, int id = -1) {
        assert(0 <= from && from < n);
        assert(0 <= to && to < n);
        assert(cost >= 0);
        g[from].push_back(Edge{to, cost, id});
#ifdef LOCAL
        built_ = false;
#endif
    }

    void add_directed_edge(int from, int to, T cost, int id = -1) { add_edge(from, to, cost, id); }

    // 無向辺の追加
    void add_undirected_edge(int u, int v, T cost, int id = -1) {
        add_edge(u, v, cost, id);
        add_edge(v, u, cost, id);
    }

    // 単一始点ダイクストラの実行
    void build(int st) { build(std::vector<int>{st}); }
    void build(std::initializer_list<int> starts) { build(std::vector<int>(starts)); }

    // 複数始点ダイクストラの実行
    void build(const std::vector<int>& starts) {
        dist.assign(n, inf);
        prev_vertex.assign(n, -1);
        prev_edge.assign(n, -1);

        using State = std::pair<T, int>;
        using Heap = std::priority_queue<State, std::vector<State>, std::greater<State>>;
#if __has_include("../components/RadixHeap.hpp")
        constexpr bool radix = std::is_integral_v<T> && sizeof(T) <= 8;
        std::conditional_t<radix, RadixHeap<T>, Heap> pq;
#else
        Heap pq;
#endif

        for (int st : starts) {
            assert(0 <= st && st < n);
            if (dist[st] == 0) continue;
            dist[st] = 0;
            pq.push({0, st});
        }

        while (!pq.empty()) {
            auto [cost, v] = pq.top();
            pq.pop();
            if (dist[v] < cost) continue;

            for (const auto& [to, c, id] : g[v]) {
                if (c >= inf - cost) continue;
                T next = cost + c;
                if (next < dist[to]) {
                    dist[to] = next;
                    prev_vertex[to] = v;
                    prev_edge[to] = id;
                    pq.push({next, to});
                }
            }
        }
#ifdef LOCAL
        built_ = true;
#endif
    }

    // 距離の取得（直接アクセス）
    T operator[](int v) const {
#ifdef LOCAL
        assert(built_ && "Dijkstra: call build() after adding edges and before querying");
#endif
        assert(0 <= v && v < n);
        return dist[v];
    }

    // 到達判定
    bool reachable(int v) const {
#ifdef LOCAL
        assert(built_ && "Dijkstra: call build() after adding edges and before querying");
#endif
        assert(0 <= v && v < n);
        return dist[v] != inf;
    }

    // 到達不能時に unreachable_val (デフォルト -1) を返す取得メソッド
    T get_dist(int v, T unreachable_val = -1) const {
        assert(0 <= v && v < n);
        return reachable(v) ? dist[v] : unreachable_val;
    }

    // 全頂点の距離ベクトルを取得（到達不能を -1 に置換する旧互換用）
    std::vector<T> get_distances(T unreachable_val = -1) const {
#ifdef LOCAL
        assert(built_ && "Dijkstra: call build() after adding edges and before querying");
#endif
        std::vector<T> res = dist;
        for (auto& val : res) {
            if (val == inf) val = unreachable_val;
        }
        return res;
    }

    // 頂点の経路復元 (始点 -> ... -> goal)
    std::vector<int> restore_path(int goal) const {
        assert(0 <= goal && goal < n);
        if (!reachable(goal)) return {};
        std::vector<int> path;
        for (int v = goal; v != -1; v = prev_vertex[v]) {
            path.push_back(v);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    // 辺 ID の復元。ID を指定しなかった辺は -1。
    std::vector<int> restore_edge_path(int goal) const {
        assert(0 <= goal && goal < n);
        if (!reachable(goal)) return {};
        std::vector<int> path;
        for (int v = goal; prev_vertex[v] != -1; v = prev_vertex[v]) {
            path.push_back(prev_edge[v]);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int v = 0; v < n; ++v) {
            if (v) std::cerr << ' ';
            if (dist[v] != inf) std::cerr << dist[v];
            else std::cerr << "INF";
        }
        std::cerr << "]\n";
#endif
    }

#ifdef LOCAL
private:
    bool built_ = false;
#endif
};

namespace internal {
template <class T>
std::vector<T> dijkstra_distances(const std::vector<std::vector<std::pair<int, T>>>& g, std::span<const int> starts, T inf) {
    assert(std::in_range<int>(g.size()));
    int n = int(g.size());
    assert(inf > 0);
    std::vector<T> dist(n, inf);
    std::vector<int> heap, pos(n, -1);

    // 4 分ヒープに各頂点を高々 1 回だけ保持する。距離が縮むときは既存の位置から上げる。
    auto decrease = [&](int v, T cost) {
        dist[v] = cost;
        int i = pos[v];
        if (i < 0) {
            i = int(heap.size());
            heap.push_back(v);
        }
        while (i > 0) {
            int parent = (i - 1) / 4;
            if (!(cost < dist[heap[parent]])) break;
            heap[i] = heap[parent];
            pos[heap[i]] = i;
            i = parent;
        }
        heap[i] = v;
        pos[v] = i;
    };
    for (int s : starts) {
        assert(0 <= s && s < n);
        if (dist[s] != 0) decrease(s, 0);
    }
    while (!heap.empty()) {
        int v = heap.front(), tail = heap.back();
        heap.pop_back();
        pos[v] = -1;
        int size = int(heap.size());
        if (size > 0) {
            int i = 0;
            while (4LL * i + 1 < size) {
                int first = 4 * i + 1, best = first;
                int end = first + std::min(4, size - first);
                for (int j = first + 1; j < end; ++j) {
                    if (dist[heap[j]] < dist[heap[best]]) best = j;
                }
                if (!(dist[heap[best]] < dist[tail])) break;
                heap[i] = heap[best];
                pos[heap[i]] = i;
                i = best;
            }
            heap[i] = tail;
            pos[tail] = i;
        }

        T cost = dist[v];
        for (const auto& [to, w] : g[v]) {
            assert(0 <= to && to < n && w >= 0);
            if (w >= inf - cost) continue;
            T next = cost + w;
            if (next < dist[to]) decrease(to, next);
        }
    }
    std::replace(dist.begin(), dist.end(), inf, T(-1));
    return dist;
}
}  // namespace internal

// 非負重みの最短距離だけを返す。到達不能は -1、有限距離は inf 未満。
// 隣接リストはコピーしない。始点数 k として O(k + (n+m) log(n+2)) 時間、追加空間 O(n)。
template <class T>
std::vector<T> dijkstra(const std::vector<std::vector<std::pair<int, T>>>& g, const std::vector<int>& starts,
                        T inf = Dijkstra<T>::default_inf()) {
    return internal::dijkstra_distances(g, starts, inf);
}

template <class T>
std::vector<T> dijkstra(const std::vector<std::vector<std::pair<int, T>>>& g, int st, T inf = Dijkstra<T>::default_inf()) {
    return internal::dijkstra_distances(g, std::span<const int>(&st, 1), inf);
}

template <class T>
std::vector<T> dijkstra(const std::vector<std::vector<std::pair<int, T>>>& g, std::initializer_list<int> starts,
                        T inf = Dijkstra<T>::default_inf()) {
    return internal::dijkstra_distances(g, starts, inf);
}
