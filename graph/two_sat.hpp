#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 2-SAT。変数 x[0..n) に 2 つの条件の論理和を m 個追加し、すべてを満たす割り当てを求める。
// 補助変数を含む変数総数 N、節総数 M に対して 2N, 2M は int に収まること。変数 0 個・節 0 個も可。
// 構築 O(n)、節追加は償却 O(1)、satisfiable は O(N+M)、answer は O(1)。空間 O(N+M)。
struct TwoSat {
    explicit TwoSat(int n) : n_(n) {
        assert(0 <= n && n <= std::numeric_limits<int>::max() / 2);
        g_.resize(2 * n);
    }

    // (x[i] == f) または (x[j] == g)。同じ条件を 2 回指定すれば値を固定できる。
    void add_clause(int i, bool f, int j, bool g) {
        assert(0 <= i && i < n_ && 0 <= j && j < n_);
        add_clause_nodes(2 * i + f, 2 * j + g);
    }

    // (i, f) は x[i] == f。真となる条件が高々 1 個であることを追加する。重複も別々に数える。
    // k 個の条件に対し償却 O(k)、追加空間 O(k)。0, 1 個なら何も追加しない。
    void add_at_most_one(const std::vector<std::pair<int, bool>>& conditions) {
        assert(conditions.size() <= std::numeric_limits<int>::max());
#ifndef NDEBUG
        for (auto [i, f] : conditions) assert(0 <= i && i < n_);
#endif
        int k = int(conditions.size());
        assert(long(edge_count_) + (k <= 4 ? long(k) * (k - 1) : 6L * k - 12) <= std::numeric_limits<int>::max());
        auto lit = [&](int i) { return 2 * conditions[i].first + conditions[i].second; };
        if (k <= 4) {
            for (int i = 0; i < k; ++i)
                for (int j = 0; j < i; ++j) add_clause_nodes(lit(i) ^ 1, lit(j) ^ 1);
            return;
        }

        // 先頭から真の条件が出たことを補助変数に伝える。最後の 4 条件は直接全対を禁止する。
        int next = int(g_.size()) / 2;
        long total = long(next) + k - 4;
        assert(total <= std::numeric_limits<int>::max() / 2);
        g_.resize(2 * total);
        int carry = lit(0);
        for (int i = 1; i <= k - 4; ++i) {
            int s = 2 * next++ + 1;
            add_clause_nodes(carry ^ 1, lit(i) ^ 1);
            add_clause_nodes(carry ^ 1, s);
            add_clause_nodes(lit(i) ^ 1, s);
            carry = s;
        }
        const int rest[] = {carry, lit(k - 3), lit(k - 2), lit(k - 1)};
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < i; ++j) add_clause_nodes(rest[i] ^ 1, rest[j] ^ 1);
    }

    bool satisfiable() {
        int n = int(g_.size());
        std::vector<int> next(n), order, stack, id(n, -1);
        std::vector<char> seen(n);
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            seen[s] = true;
            stack.push_back(s);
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

        // 含意 u → v には対偶 ¬v → ¬u がある。これを使い逆グラフを持たずに強連結成分を求める。
        int count = 0;
        for (int i = n - 1; i >= 0; --i) {
            int s = order[i];
            if (id[s] != -1) continue;
            id[s] = count;
            stack.push_back(s);
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                for (int u : g_[v ^ 1]) {
                    if (id[u ^ 1] != -1) continue;
                    id[u ^ 1] = count;
                    stack.push_back(u ^ 1);
                }
            }
            ++count;
        }

        // トポロジカル順で後ろの成分に対応する条件を真にする。
        answer_.resize(n_);
        for (int i = 0; i < n / 2; ++i) {
            if (id[2 * i] == id[2 * i + 1]) return valid_ = false;
            if (i < n_) answer_[i] = id[2 * i] < id[2 * i + 1];
        }
        return valid_ = true;
    }

    // satisfiable() が true を返した後に呼ぶ。次の節追加・再計算まで有効。補助変数は含まない。
    const std::vector<bool>& answer() const {
        assert(valid_);
        return answer_;
    }

    void dump() const {
#ifdef LOCAL
        auto print = [&](int v) {
            if (v / 2 < n_) std::cerr << "x[" << v / 2 << "]=" << v % 2;
            else std::cerr << "aux[" << v / 2 - n_ << "]=" << v % 2;
        };
        for (int v = 0; v < int(g_.size()); ++v) {
            print(v);
            std::cerr << " ->";
            for (int u : g_[v]) {
                std::cerr << ' ';
                print(u);
            }
            std::cerr << '\n';
        }
#endif
    }

private:
    int n_, edge_count_ = 0;
    void add_clause_nodes(int a, int b) {
        assert(edge_count_ <= std::numeric_limits<int>::max() - 2);
        g_[a ^ 1].push_back(b);
        g_[b ^ 1].push_back(a);
        edge_count_ += 2;
        valid_ = false;
    }

    std::vector<std::vector<int>> g_;
    std::vector<bool> answer_;
    bool valid_ = false;
};
