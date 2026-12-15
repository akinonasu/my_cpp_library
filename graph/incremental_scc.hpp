#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 有向辺を順に追加し、各辺 i が初めて閉路に含まれる時刻 t >= i を返す（最後までなければ -1）。
// 頂点は [0,n)、時刻は 0 始まり。自己辺の答えは i。多重辺、空グラフも可。
// 答えの時刻に各辺の両端を Union-Find で併合すると、各時刻の強連結成分を復元できる。
// 辺数を m としてオフラインで時間 O(n + m log(m+1))、追加空間 O(n + m)。
inline std::vector<int> incremental_scc(int n, const std::vector<std::pair<int, int>>& edges) {
    assert(n >= 0);
    int m = int(edges.size());
    struct Edge {
        int from, to, id;
    };
    std::vector<Edge> a;
    std::vector<int> time(m, -1), comp(n, -1);
    int k = 0;
    for (int i = 0; i < m; ++i) {
        auto [u, v] = edges[i];
        assert(0 <= u && u < n && 0 <= v && v < n);
        // DFS で近い頂点をまとめて参照できるように初出順に振り直す。
        if (comp[u] == -1) comp[u] = k++;
        if (comp[v] == -1) comp[v] = k++;
        a.push_back({comp[u], comp[v], i});
    }
    std::fill(comp.begin(), comp.end(), -1);

    // 各分割で使う隣接リストを配列で再利用する。DFS で全辺を取り出すと空に戻る。
    std::vector<int> head(k, -1), rev(k, -1), next(m), prev(m), order, stack;
    auto scc = [&](int begin, int end, int mid) {
        for (int i = begin; i < end; ++i) {
            auto [u, v, id] = a[i];
            if (id > mid) continue;
            next[i] = std::exchange(head[u], i);
            prev[i] = std::exchange(rev[v], i);
        }
        // 非再帰 DFS。comp は未訪問なら -1、帰りがけ順を求める間は訪問済みなら -2。
        order.clear();
        for (int i = begin; i < end; ++i) {
            int s = a[i].from;
            if (a[i].id > mid || comp[s] != -1) continue;
            comp[s] = -2;
            stack.push_back(s);
            while (!stack.empty()) {
                int u = stack.back();
                int e = head[u];
                if (e == -1) {
                    order.push_back(u);
                    stack.pop_back();
                    continue;
                }
                head[u] = next[e];
                int v = a[e].to;
                if (comp[v] != -1) continue;
                comp[v] = -2;
                stack.push_back(v);
            }
        }
        // 逆グラフで各成分に代表頂点を割り当てる。
        for (int i = int(order.size()) - 1; i >= 0; --i) {
            int s = order[i];
            if (comp[s] != -2) continue;
            comp[s] = s;
            stack.push_back(s);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int e = rev[u]; e != -1; e = prev[e]) {
                    int v = a[e].from;
                    if (comp[v] != -2) continue;
                    comp[v] = s;
                    stack.push_back(v);
                }
                rev[u] = -1;
            }
        }
    };

    // 候補辺 a[begin,end) の答えを [l,r] から探す。最初に最終状態を調べ、未成立の辺を除く。
    auto solve = [&](auto&& self, int begin, int end, int l, int r, bool check_last) -> void {
        if (begin == end || l == m) return;
        if (l == r) {
            for (int i = begin; i < end; ++i) time[a[i].id] = l;
            return;
        }
        // 前半に閉路がなければ、最後の 1 辺でまとめて閉じる場合を先に切り分ける。
        // 片寄った分割の左では必ず二等分し、右は即座に確定するので深さは O(log m)。
        int mid = check_last ? r - 1 : l + (r - l) / 2;
        scc(begin, end, mid);
        int split = begin;
        for (int i = begin; i < end; ++i) {
            auto& [u, v, id] = a[i];
            if (id <= mid && comp[u] == comp[v]) {
                // 以前の閉路はすべて現在の成分内にあるため、左には内部辺だけを残す。
                std::swap(a[i], a[split++]);
            } else {
                // 以後も成分は分離しないので、右では各成分を代表頂点に縮約する。
                if (comp[u] != -1) u = comp[u];
                if (comp[v] != -1) v = comp[v];
            }
        }
        for (int v : order) comp[v] = -1;
        self(self, begin, split, l, mid, false);
        self(self, split, end, mid + 1, r, split == begin);
    };
    solve(solve, 0, m, 0, m, true);
    return time;
}
