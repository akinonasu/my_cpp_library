#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
#include <utility>
#include <vector>

namespace internal {
#ifdef LOCAL
inline void dump_unionfind(const std::vector<int>& parent) {
    int n = int(parent.size());
    std::vector<std::vector<int>> groups(n);
    for (int i = 0; i < n; ++i) {
        int u = i;
        while (parent[u] >= 0)
            u = parent[u];
        groups[u].push_back(i);
    }
    for (const auto& group : groups) {
        if (group.empty()) continue;
        std::cerr << '[';
        for (int i = 0; i < int(group.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << group[i];
        }
        std::cerr << "]\n";
    }
}
#endif
}  // namespace internal

// 基本的な Union-Find (経路圧縮 + Union by Size)
// 頂点数からの構築 O(N)、初期辺 M 本からの構築 O(N + M α(N))、空間 O(N)。
// 時間計算量: merge, leader, same, size は償却 O(α(N))、count は O(1)、groups は O(N α(N))
// 事前条件: 頂点番号は 0-indexed で [0, N)
struct UnionFind {
    UnionFind() = default;
    explicit UnionFind(int n) : data_(n, -1), comp_(n) { assert(n >= 0); }

    // 辺リストは入力順、隣接リストは行順に両端を併合する。自己ループ・多重辺も可。
    UnionFind(int n, const std::vector<std::pair<int, int>>& edges) : UnionFind(n) {
        for (auto [u, v] : edges) merge(u, v);
    }

    explicit UnionFind(const std::vector<std::vector<int>>& g) : UnionFind(int(g.size())) {
        for (int u = 0; u < int(g.size()); ++u)
            for (int v : g[u]) merge(u, v);
    }

    int leader(int u) {
        assert(0 <= u && u < int(data_.size()));
        if (data_[u] < 0) return u;
        return data_[u] = leader(data_[u]);
    }

    bool same(int u, int v) { return leader(u) == leader(v); }

    // すでに同じ連結成分なら false、新しく併合したなら true を返す
    bool merge(int u, int v) {
        return merge_with(u, v, [](int, int) {});
    }

    // 戻り値は merge と同じ。併合に成功した直後だけ f(残る根, 吸収された元の根) を 1 回呼ぶ。
    // 同じ大きさなら u 側の根が残る。f の処理を除いて償却 O(α(N))。
    template <class F>
    bool merge_with(int u, int v, F f) {
        u = leader(u);
        v = leader(v);
        if (u == v) return false;
        if (-data_[u] < -data_[v]) std::swap(u, v);
        data_[u] += data_[v];
        data_[v] = u;
        --comp_;
        f(u, v);
        return true;
    }

    int size(int u) { return -data_[leader(u)]; }

    int count() const { return comp_; }

    std::vector<std::vector<int>> groups() {
        int n = int(data_.size());
        std::vector<int> leader_buf(n), group_size(n);
        for (int i = 0; i < n; ++i) {
            leader_buf[i] = leader(i);
            ++group_size[leader_buf[i]];
        }
        std::vector<std::vector<int>> res(n);
        for (int i = 0; i < n; ++i)
            res[i].reserve(group_size[i]);
        for (int i = 0; i < n; ++i)
            res[leader_buf[i]].push_back(i);
        std::erase_if(res, [](const auto& v) { return v.empty(); });
        return res;
    }

    void dump() const {
#ifdef LOCAL
        internal::dump_unionfind(data_);
#endif
    }

   private:
    std::vector<int> data_;
    int comp_ = 0;
};

// ポテンシャル付き Union-Find (重み付き Union-Find)
// 空間計算量: O(N)
// 時間計算量: merge, leader, same, weight, diff, size は償却 O(α(N))
// 事前条件: 型 T は +, -, +=, -=, ==, 単項 - および T{} (単位元) を持つアーベル群であること
template <class T = long>
struct WeightedUnionFind {
    WeightedUnionFind() = default;
    explicit WeightedUnionFind(int n) : data_(n, -1), diff_weight_(n, T{}), comp_(n) { assert(n >= 0); }

    int leader(int u) {
        assert(0 <= u && u < int(data_.size()));
        if (data_[u] < 0) return u;
        int r = leader(data_[u]);
        diff_weight_[u] += diff_weight_[data_[u]];
        return data_[u] = r;
    }

    bool same(int u, int v) { return leader(u) == leader(v); }

    // 根を基準とした u のポテンシャルを返す
    T weight(int u) {
        leader(u);
        return diff_weight_[u];
    }

    // weight(v) - weight(u) を返す (事前条件: same(u, v) == true)
    T diff(int u, int v) {
        assert(same(u, v));
        return weight(v) - weight(u);
    }

    // weight(v) - weight(u) == w となるように併合する
    // すでに同じ連結成分にある場合、矛盾しなければ true、矛盾すれば false を返す
    bool merge(int u, int v, T w) {
        int ru = leader(u);
        int rv = leader(v);
        if (ru == rv) return diff_weight_[v] - diff_weight_[u] == w;
        w += diff_weight_[u];
        w -= diff_weight_[v];
        if (-data_[ru] < -data_[rv]) {
            std::swap(ru, rv);
            w = -w;
        }
        data_[ru] += data_[rv];
        data_[rv] = ru;
        diff_weight_[rv] = w;
        --comp_;
        return true;
    }

    int size(int u) { return -data_[leader(u)]; }

    int count() const { return comp_; }

    void dump() const {
#ifdef LOCAL
        internal::dump_unionfind(data_);
#endif
    }

   private:
    std::vector<int> data_;
    std::vector<T> diff_weight_;
    int comp_ = 0;
};

// Undo / Rollback 可能な Union-Find (経路圧縮なし + Union by Size)
// 空間計算量: O(N + Q) (Q は merge 回数)
// 時間計算量: merge, leader, same, size は最悪 O(log N)、undo, count, time は O(1)
struct UndoUnionFind {
    UndoUnionFind() = default;
    explicit UndoUnionFind(int n) : data_(n, -1), comp_(n) { assert(n >= 0); }

    int leader(int u) const {
        assert(0 <= u && u < int(data_.size()));
        while (data_[u] >= 0)
            u = data_[u];
        return u;
    }

    bool same(int u, int v) const { return leader(u) == leader(v); }

    // merge 1回につき履歴を1つ積む (失敗時もダミーを積むため、1 merge に 1 undo が対応)
    bool merge(int u, int v) {
        u = leader(u);
        v = leader(v);
        if (u == v) {
            history_.push_back({-1, 0});
            return false;
        }
        if (-data_[u] < -data_[v]) std::swap(u, v);
        history_.push_back({v, data_[v]});
        data_[u] += data_[v];
        data_[v] = u;
        --comp_;
        return true;
    }

    void undo() {
        assert(!history_.empty());
        auto [v, dv] = history_.back();
        history_.pop_back();
        if (v != -1) {
            int u = data_[v];
            data_[u] -= dv;
            data_[v] = dv;
            ++comp_;
        }
    }

    // 現在の履歴位置 (スナップショット) を返す
    int time() const { return int(history_.size()); }

    // 履歴位置 t の状態まで巻き戻す (事前条件: 0 <= t <= time())
    void rollback(int t) {
        assert(0 <= t && t <= int(history_.size()));
        while (int(history_.size()) > t)
            undo();
    }

    int size(int u) const { return -data_[leader(u)]; }

    int count() const { return comp_; }

    void dump() const {
#ifdef LOCAL
        internal::dump_unionfind(data_);
#endif
    }

   private:
    std::vector<int> data_;
    std::vector<std::pair<int, int>> history_;
    int comp_ = 0;
};

// 部分永続 Union-Find (経路圧縮なし + Union by Size)
// 空間計算量: O(N + Q) (Q は merge 回数)
// 時間計算量: merge, leader(u, t), same(u, v, t), size(u, t) は最悪 O(log N)
struct PartiallyPersistentUnionFind {
    PartiallyPersistentUnionFind() = default;
    explicit PartiallyPersistentUnionFind(int n) : data_(n, -1), time_(n, -1), size_hist_(n, {{0, 1}}) { assert(n >= 0); }

    // 時刻 t (0 <= t <= now()) における u の代表元を返す
    int leader(int u, int t) const {
        assert(0 <= u && u < int(data_.size()));
        assert(0 <= t && t <= now_);
        while (time_[u] != -1 && time_[u] <= t)
            u = data_[u];
        return u;
    }

    bool same(int u, int v, int t) const { return leader(u, t) == leader(v, t); }

    // 時刻 t における u の連結成分のサイズを返す
    int size(int u, int t) const {
        u = leader(u, t);
        auto it = std::upper_bound(size_hist_[u].begin(), size_hist_[u].end(), std::pair<int, int>{t, std::numeric_limits<int>::max()});
        return std::prev(it)->second;
    }

    // 時刻を 1 進めて u と v を併合し、新しい時刻を返す
    int merge(int u, int v) {
        assert(now_ < std::numeric_limits<int>::max());
        ++now_;
        u = leader(u, now_);
        v = leader(v, now_);
        if (u == v) return now_;
        if (-data_[u] < -data_[v]) std::swap(u, v);
        data_[u] += data_[v];
        data_[v] = u;
        time_[v] = now_;
        size_hist_[u].push_back({now_, -data_[u]});
        return now_;
    }

    int now() const { return now_; }

    void dump() const {
#ifdef LOCAL
        internal::dump_unionfind(data_);
#endif
    }

   private:
    std::vector<int> data_;
    std::vector<int> time_;
    std::vector<std::vector<std::pair<int, int>>> size_hist_;
    int now_ = 0;
};
