#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

// 2-SAT。変数 x[0..n) に 2 つの条件の論理和を m 個追加し、すべてを満たす割り当てを求める。
// 2n, 2m は int に収まること。変数 0 個・節 0 個も可。
// 構築 O(n)、節追加は償却 O(1)、satisfiable は O(n+m)、answer は O(1)。空間 O(n+m)。
struct TwoSat {
    explicit TwoSat(int n) {
        assert(0 <= n && n <= std::numeric_limits<int>::max() / 2);
        g_.resize(2 * n);
    }

    // (x[i] == f) または (x[j] == g)。同じ条件を 2 回指定すれば値を固定できる。
    void add_clause(int i, bool f, int j, bool g) {
        assert(0 <= i && i < int(g_.size()) / 2 && 0 <= j && j < int(g_.size()) / 2);
        int a = 2 * i + f, b = 2 * j + g;
        g_[a ^ 1].push_back(b);
        g_[b ^ 1].push_back(a);
        valid_ = false;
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
        answer_.resize(n / 2);
        for (int i = 0; i < n / 2; ++i) {
            if (id[2 * i] == id[2 * i + 1]) return valid_ = false;
            answer_[i] = id[2 * i] < id[2 * i + 1];
        }
        return valid_ = true;
    }

    // satisfiable() が true を返した後に呼ぶ。次の節追加・再計算まで有効。
    const std::vector<bool>& answer() const {
        assert(valid_);
        return answer_;
    }

    void dump() const {
#ifdef LOCAL
        for (int v = 0; v < int(g_.size()); ++v) {
            std::cerr << "x[" << v / 2 << "]=" << v % 2 << " ->";
            for (int u : g_[v]) std::cerr << " x[" << u / 2 << "]=" << u % 2;
            std::cerr << '\n';
        }
#endif
    }

private:
    std::vector<std::vector<int>> g_;
    std::vector<bool> answer_;
    bool valid_ = false;
};
