#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 永続 Li Chao 木。版 0 は空。任意の版に直線・線分を追加し、別の版を作る。
// 問い合わせる x 座標は構築時に全て渡す（未整列・重複・空も可）。係数・座標は long 全域。
// n 個の座標で構築 O(n log(n+2))、初期空間 O(n+1)。座標数・版数・節点数は int に収まること。
// 直線・線分の追加はそれぞれ償却時間・追加空間 O(log(n+2))、O(log²(n+2))。
// size・versions は O(1)、query は O(log(n+2))。最小値は符号付き 128 bit。
struct PersistentLiChaoTree {
    explicit PersistentLiChaoTree(const std::vector<long>& xs) : xs_(xs) {
        std::sort(xs_.begin(), xs_.end());
        xs_.erase(std::unique(xs_.begin(), xs_.end()), xs_.end());
    }

    int size() const { return int(xs_.size()); }
    int versions() const { return int(roots_.size()); }

    // 版 v の全体に y = ax + b を追加し、新しい版番号を返す。
    int add_line(int v, long a, long b) { return append(v, 0, size(), a, b); }

    // 範囲 [l, r) にのみ追加する。座標を含まない場合も新しい版を作る。
    int add_segment(int v, long l, long r, long a, long b) {
        assert(l <= r);
        return append(v, index(l), index(r), a, b);
    }

    // 未登録の座標または有効な直線がなければ {false, 0}。
    std::pair<bool, __int128_t> query(int v, long x) const {
        assert(0 <= v && v < versions());
        int p = index(x);
        if (p == size() || xs_[p] != x) return {false, 0};
        int k = roots_[v], l = 0, r = size();
        bool found = false;
        __int128_t best = 0;
        while (k) {
            const auto& node = nodes_[k];
            if (node.line) {
                auto y = lines_[node.line].eval(x);
                if (!found || y < best) best = y;
                found = true;
            }
            int m = l + (r - l) / 2;
            if (p < m) {
                k = node.left;
                r = m;
            } else {
                k = node.right;
                l = m;
            }
        }
        return {found, best};
    }

    // 最後に作った版の各座標と最小値を出力する。
    void dump() const {
#ifdef LOCAL
        for (long x : xs_) {
            auto [ok, y] = query(versions() - 1, x);
            std::cerr << x << ' ';
            if (!ok) {
                std::cerr << "INF\n";
                continue;
            }
            if (y < 0) {
                std::cerr << '-';
                y = -y;
            }
            char digits[40];
            int n = 0;
            do {
                digits[n++] = char('0' + y % 10);
                y /= 10;
            } while (y);
            while (n) std::cerr << digits[--n];
            std::cerr << '\n';
        }
#endif
    }

   private:
    struct Line {
        long a, b;
        __int128_t eval(long x) const { return __int128_t(a) * x + b; }
    };
    struct Node {
        int line, left, right;
    };
    std::vector<long> xs_;
    std::vector<int> roots_{0};
    std::vector<Line> lines_{{0, 0}};
    std::vector<Node> nodes_{{0, 0, 0}};

    int index(long x) const { return int(std::lower_bound(xs_.begin(), xs_.end(), x) - xs_.begin()); }

    int append(int v, int l, int r, long a, long b) {
        assert(0 <= v && v < versions() && versions() < std::numeric_limits<int>::max());
        int root = roots_[v];
        lines_.push_back({a, b});
        if (l < r) root = add(root, 0, size(), l, r, versions());
        roots_.push_back(root);
        return versions() - 1;
    }

    int add(int k, int l, int r, int ql, int qr, int id) {
        Node node = nodes_[k];
        int m = l + (r - l) / 2;
        if (ql <= l && r <= qr) {
            // 中央で最小の直線を残す。もう一方が勝てるのは高々片側。
            auto better = [&](int i) { return lines_[id].eval(xs_[i]) < lines_[node.line].eval(xs_[i]); };
            if (!node.line || better(m)) std::swap(node.line, id);
            if (id && better(l))
                node.left = add(node.left, l, m, ql, qr, id);
            else if (id && better(r - 1))
                node.right = add(node.right, m, r, ql, qr, id);
        } else {
            if (ql < m) node.left = add(node.left, l, m, ql, qr, id);
            if (m < qr) node.right = add(node.right, m, r, ql, qr, id);
        }
        assert(nodes_.size() < std::numeric_limits<int>::max());
        nodes_.push_back(node);
        return int(nodes_.size()) - 1;
    }
};
