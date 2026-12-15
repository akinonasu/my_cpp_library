#pragma once
#include <cassert>
#include <utility>
#include <vector>

// [0, n) の置換 k 個が生成する群の位数を T で返す（決定的な Schreier–Sims 法）。
// n >= 0。生成元が空なら 1。T は整数から構築でき、積が収まる型か ModInt を使う。
// T 上の演算を O(1) として、最悪時間 O(k n² + n⁶)、追加空間 O(n³)。
template <class T>
T permutation_group_order(int n, const std::vector<std::vector<int>>& generators) {
    assert(n >= 0);
    using Perm = std::vector<int>;
    struct Entry {
        Perm p, inv;
        int done = 0;
    };
    // 第 i 段は [0, i) を固定する部分群。i の行き先ごとに代表元を 1 つ持つ。
    // i 自身に対応する恒等置換は省略する。
    std::vector<std::vector<Entry>> rep(n);
    std::vector<std::vector<std::pair<int, int>>> strong(n);
    std::vector<Perm> id(n, Perm(n, -1));
    Perm cursor(n), p(n);
    int level = -1;
    auto sift = [&](int first, bool input) {
        for (int i = first; i < n; ++i) {
            int x = p[i];
            if (x == i) continue;
            if (id[i][x] == -1) {
                Perm inv(n);
                for (int j = 0; j < n; ++j) inv[p[j]] = j;
                id[i][x] = int(rep[i].size());
                rep[i].push_back({p, std::move(inv)});
                // 同じ段の軌道を広げただけなら、既存の生成元の積なので追加の生成元は不要。
                if (input || i > first) {
                    for (int j = 0; j <= i; ++j) {
                        strong[j].emplace_back(i, id[i][x]);
                        cursor[j] = 0;
                    }
                }
                level = i;
                return;
            }
            // 代表元の逆を左から掛け、i も固定して次の段へ進む。
            const auto& inv = rep[i][id[i][x]].inv;
            p[i] = i;
            for (int j = i + 1; j < n; ++j) p[j] = inv[p[j]];
        }
    };
    for (const auto& g : generators) {
        assert(int(g.size()) == n);
        p = g;
        sift(0, true);
        // 各段の強生成元 × 代表元を 1 回ずつ調べる。深い段を先に閉じ、冗長な生成元を減らす。
        // 閉じればどの積も各段の代表元の積に一意に分解できる。
        while (level >= 0) {
            int i = level;
            if (cursor[i] == int(rep[i].size())) {
                --level;
                continue;
            }
            auto& r = rep[i][cursor[i]];
            if (r.done == int(strong[i].size())) {
                ++cursor[i];
                continue;
            }
            auto [j, k] = strong[i][r.done++];
            const auto& s = rep[j][k].p;
            for (int t = 0; t < n; ++t) p[t] = s[r.p[t]];
            sift(i, false);
        }
    }
    T order = 1;
    for (const auto& row : rep) order *= int(row.size()) + 1;
    return order;
}
