#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 有向グラフの強連結成分分解。成分 ID は 0 始まりのトポロジカル順。空グラフも可。
// 初期化・空間 O(n+m)、辺追加は償却 O(1)。追加後の最初の問い合わせで O(n+m) で再構築する。
// 以後 scc, ids, size, operator[] は O(1)。build_dag は重複除去を含め O(n+m log(m+2))。
// scc, ids の戻り値は次の再構築まで有効。
struct StronglyConnectedComponents {
    explicit StronglyConnectedComponents(int n) : g_(n), rev_(n) { assert(n >= 0); }

    explicit StronglyConnectedComponents(const std::vector<std::vector<int>>& g)
        : StronglyConnectedComponents(int(g.size())) {
        for (int v = 0; v < int(g.size()); ++v)
            for (int u : g[v]) add_edge(v, u);
    }

    void add_edge(int from, int to) {
        assert(0 <= from && from < int(g_.size()));
        assert(0 <= to && to < int(g_.size()));
        g_[from].push_back(to);
        rev_[to].push_back(from);
        built_ = false;
    }

    const std::vector<std::vector<int>>& scc() const {
        build();
        return groups_;
    }

    const std::vector<int>& ids() const {
        build();
        return id_;
    }

    int size() const { return int(scc().size()); }

    int operator[](int v) const {
        assert(0 <= v && v < int(g_.size()));
        return ids()[v];
    }

    // 各成分を 1 頂点に縮約し、行き先を昇順に並べる。
    std::vector<std::vector<int>> build_dag() const {
        std::vector<std::vector<int>> dag(size());
        for (int v = 0; v < int(g_.size()); ++v) {
            for (int u : g_[v]) {
                if (id_[v] != id_[u]) dag[id_[v]].push_back(id_[u]);
            }
        }
        for (auto& adj : dag) {
            std::sort(adj.begin(), adj.end());
            adj.erase(std::unique(adj.begin(), adj.end()), adj.end());
        }
        return dag;
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& group : scc()) {
            std::cerr << '[';
            for (int i = 0; i < int(group.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << group[i];
            }
            std::cerr << "]\n";
        }
#endif
    }

private:
    std::vector<std::vector<int>> g_, rev_;
    mutable std::vector<int> id_;
    mutable std::vector<std::vector<int>> groups_;
    mutable bool built_ = false;

    void build() const {
        if (built_) return;
        int n = int(g_.size());
        groups_.clear();
        id_.assign(n, -1);

        // 非再帰 DFS の帰りがけ順を記録する。
        std::vector<int> next(n), stack, order;
        std::vector<char> seen(n);
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            stack.push_back(s);
            seen[s] = true;
            while (!stack.empty()) {
                int v = stack.back();
                if (next[v] == int(g_[v].size())) {
                    order.push_back(v);
                    stack.pop_back();
                    continue;
                }
                int u = g_[v][next[v]++];
                if (seen[u]) continue;
                seen[u] = true;
                stack.push_back(u);
            }
        }

        // 逆グラフを帰りがけ順の後ろから探索する。
        for (int i = n - 1; i >= 0; --i) {
            int s = order[i];
            if (id_[s] != -1) continue;
            int id = int(groups_.size());
            auto& group = groups_.emplace_back();
            id_[s] = id;
            stack.push_back(s);
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                group.push_back(v);
                for (int u : rev_[v]) {
                    if (id_[u] != -1) continue;
                    id_[u] = id;
                    stack.push_back(u);
                }
            }
        }
        built_ = true;
    }
};
