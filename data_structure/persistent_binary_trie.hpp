#pragma once

#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

// 永続 Binary Trie。版 0 は空で、insert(v, x) は版 v に 1 個加えた新しい版番号を返す。
// 問い合わせは「版 r の多重集合 − 版 l の多重集合」。全ての値で版 l の個数が版 r 以下であること。
// 版 i が配列の先頭 i 個なら差は [l, r)。分岐した場合は版番号の大小だけでは判定できない。
// 値と XOR マスクは 0 以上 2^B 未満。順位は 0 始まりで、範囲外や空の XOR 検索は -1。
// 構築・size・versions は O(1)、挿入は償却 O(B)、検索は O(B)。
// q 回の挿入で空間 O(1+qB)。節点数 1+q(B+1) は int に収まること。
template <int B = 63>
struct PersistentBinaryTrie {
    static_assert(1 <= B && B <= 63);

    int versions() const { return int(roots_.size()); }

    int size(int v) const {
        assert(0 <= v && v < versions());
        return nodes_[roots_[v]].count;
    }

    int insert(int v, long x) {
        assert(0 <= v && v < versions() && 0 <= x && (x >> B) == 0);
        int u = extend(roots_[v]);
        roots_.push_back(u);
        for (int i = B - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            int w = extend(nodes_[u].child[b]);
            nodes_[u].child[b] = w;
            u = w;
        }
        return versions() - 1;
    }

    int count(int l, int r, long x) const {
        assert(0 <= l && l < versions() && 0 <= r && r < versions());
        if (x < 0 || (x >> B) != 0) return 0;
        int u = roots_[l], v = roots_[r];
        for (int i = B - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            u = nodes_[u].child[b];
            v = nodes_[v].child[b];
        }
        return nodes_[v].count - nodes_[u].count;
    }

    // 差に含まれる各値と x の XOR を昇順に並べたときの k 番目。元の値ではなく XOR を返す。
    long kth_smallest(int l, int r, int k, long x = 0) const {
        assert(0 <= x && (x >> B) == 0);
        if (k < 0 || k >= size(r) - size(l)) return -1;
        int u = roots_[l], v = roots_[r];
        long ans = 0;
        for (int i = B - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            int n = nodes_[nodes_[v].child[b]].count - nodes_[nodes_[u].child[b]].count;
            if (k >= n) {
                k -= n;
                ans |= 1L << i;
                b ^= 1;
            }
            u = nodes_[u].child[b];
            v = nodes_[v].child[b];
        }
        return ans;
    }

    long min_xor(int l, int r, long x) const { return kth_smallest(l, r, 0, x); }
    long max_xor(int l, int r, long x) const { return kth_smallest(l, r, size(r) - size(l) - 1, x); }

    // 最後に作った版を重複も含めて昇順に出力する。
    void dump() const {
#ifdef LOCAL
        int v = versions() - 1;
        std::cerr << "PersistentBinaryTrie (v=" << v << "): [";
        for (int i = 0; i < size(v); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << kth_smallest(0, v, i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Node {
        int child[2] = {};
        int count = 0;
    };
    std::vector<Node> nodes_{Node{}};  // 節点 0 は空の部分木
    std::vector<int> roots_{0};

    int extend(int v) {
        assert(nodes_.size() < std::numeric_limits<int>::max());
        Node t = nodes_[v];
        ++t.count;
        nodes_.push_back(t);
        return int(nodes_.size()) - 1;
    }
};
