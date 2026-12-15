#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
#include "../data_structure/segtree/applied_segtree.hpp"
#include "../data_structure/segtree/lazy_segtree.hpp"
#include "heavy_light_decomposition.hpp"

// 固定の無向グラフに中心を 1 頂点追加し、中心と各頂点 v を重み a[v] で結んだグラフの全域最小カット。
// 1 <= n <= 2^29。無向辺は両方向に登録する。多重辺・自己ループ・非連結も可。
// 重みはすべて非負で、更新後も全辺の重みの総和は long の最大値の 1/4 未満とする。
// 構築 O(n(n+m) log(n+1))、set は O(log²(n+1))、get・min_cut は O(1)。
// 構築時の追加空間 O(n)、保持空間 O(n)。
struct DynamicStarMinCut {
    DynamicStarMinCut(const std::vector<std::vector<std::pair<int, long>>>& g, const std::vector<long>& a)
        : a_(a), hld_(2 * int(g.size()) - 1) {
        int n = int(g.size());
        assert(n > 0 && n <= (1 << 29) && g.size() == a.size());
        std::vector<int> group(n), node(n);
        std::iota(group.begin(), group.end(), 0);
        node = group;
        std::vector<std::vector<int>> members(n);
        std::vector<long> cut(2 * n - 1), sum(2 * n - 1);
        for (int v = 0; v < n; ++v) {
            assert(a[v] >= 0);
            members[v].push_back(v);
            sum[v] = a[v];
            for (auto [u, w] : g[v]) {
                assert(0 <= u && u < n && w >= 0);
                if (u != v) cut[v] += w;
            }
        }

        // 中心を含まない非空集合 X の値は、固定辺のカット + X の中心辺の和。
        // 最小次数順で最後に残る 2 頂点を分ける X は、ある v ∈ X の単点カットに勝てない。
        // したがって単点を候補に記録済みなら、この 2 頂点を縮約してよい。
        auto find_pair = [&]() -> std::pair<int, int> {
            // 重い順で 2 番目の次数以上の辺を切るなら、2 頂点以上の X は必ず単点で代用できる。
            long first = 0, second = 0;
            for (int v = 0; v < n; ++v) {
                if (members[v].empty()) continue;
                long d = cut[node[v]];
                second = std::max(second, std::min(first, d));
                first = std::max(first, d);
            }
            // 両端それぞれの重み付き次数の半分以上を占める辺は、直ちに縮約できる。
            // X に片方だけ含むとき、X が単点でない限りその端点を除いても値は増えない。
            for (int x = 0; x < n; ++x) {
                int s = group[x];
                for (auto [y, w] : g[x]) {
                    int t = group[y];
                    if (s != t && (w >= second || 2 * w >= std::max(cut[node[s]], cut[node[t]]))) return {s, t};
                }
            }

            using Arg = applied_seg::ArgMin<long>;
            std::vector<Arg::S> degree(n, Arg::e());
            int count = 0, isolated = -1;
            for (int v = 0; v < n; ++v) {
                if (members[v].empty()) continue;
                if (cut[node[v]] == 0) {
                    if (isolated != -1) return {isolated, v};
                    isolated = v;
                    continue;
                }
                degree[v] = {cut[node[v]], v};
                ++count;
            }
            RangeArgMin<> tree(degree);
            for (; count > 2; --count) {
                int v = tree.all_prod().idx;
                tree.set(v, Arg::e());
                for (int x : members[v]) {
                    for (auto [y, w] : g[x]) {
                        auto [d, u] = tree.get(group[y]);
                        if (u != -1 && w > 0) tree.set(u, {d - w, u});
                    }
                }
            }
            int s = tree.all_prod().idx;
            tree.set(s, Arg::e());
            return {s, tree.all_prod().idx};
        };
        for (int p = n; p < 2 * n - 1; ++p) {
            auto [s, t] = find_pair();
            if (members[s].size() < members[t].size()) std::swap(s, t);
            long between = 0;
            for (int x : members[t])
                for (auto [y, w] : g[x])
                    if (group[y] == s) between += w;
            int l = node[s], r = node[t];
            cut[p] = (cut[l] - between) + (cut[r] - between);
            sum[p] = sum[l] + sum[r];
            hld_.add_edge(p, l);
            hld_.add_edge(p, r);
            for (int x : members[t]) {
                group[x] = s;
                members[s].push_back(x);
            }
            std::vector<int>().swap(members[t]);
            node[s] = p;
        }

        // 縮約木の各頂点に、その部分木の葉全体を選んだ場合のカットを持たせる。
        hld_.build(2 * n - 2);
        std::vector<long> values(2 * n - 1);
        for (int v = 0; v < 2 * n - 1; ++v) values[hld_.index(v)] = cut[v] + sum[v];
        seg_ = RangeAddMin<>(values);
    }

    long get(int v) const {
        assert(0 <= v && v < int(a_.size()));
        return a_[v];
    }

    void set(int v, long w) {
        assert(0 <= v && v < int(a_.size()) && w >= 0);
        long delta = w - a_[v];
        a_[v] = w;
        hld_.path_query(v, 2 * int(a_.size()) - 2, false, [&](int l, int r) { seg_.apply(l, r, delta); });
    }

    long min_cut() const { return seg_.all_prod(); }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(a_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << a_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<long> a_;
    HeavyLightDecomposition hld_;
    RangeAddMin<> seg_;
};
