#pragma once

#include <cassert>
#include <iostream>
#include <vector>

// 非負整数の多重集合。値・XOR マスクは B ビット以内、1 <= B <= 63。順位は 0 始まり。
// 空の構築・size・empty・xor_all は O(1)。n 要素からの構築 O(1+nB)。
// 挿入は償却 O(B)、削除・個数・順位・XOR 検索は O(B)。
// 挿入回数 q に対し空間 O(1+qB)。削除しても節点は保持する。節点数・要素数は int に収まること。
template <int B = 63>
struct BinaryTrie {
    static_assert(1 <= B && B <= 63);

    BinaryTrie() = default;

    template <class T>
    explicit BinaryTrie(const std::vector<T>& a) {
        for (long x : a) insert(x);
    }

    int size() const { return nodes_[0].count; }
    bool empty() const { return size() == 0; }

    void insert(long x) {
        assert(x >= 0 && (x >> B) == 0);
        x ^= mask_;
        int v = 0;
        ++nodes_[v].count;
        for (int i = B - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            if (nodes_[v].child[b] == -1) {
                nodes_[v].child[b] = int(nodes_.size());
                nodes_.emplace_back();
            }
            v = nodes_[v].child[b];
            ++nodes_[v].count;
        }
    }

    int count(long x) const {
        if (x < 0 || (x >> B) != 0) return 0;
        x ^= mask_;
        int v = 0;
        for (int i = B - 1; i >= 0; --i) {
            v = nodes_[v].child[(x >> i) & 1];
            if (v == -1) return 0;
        }
        return nodes_[v].count;
    }

    // 1 個だけ削除する。存在しなければ false。
    bool erase(long x) {
        if (count(x) == 0) return false;
        x ^= mask_;
        int v = 0;
        --nodes_[v].count;
        for (int i = B - 1; i >= 0; --i) {
            v = nodes_[v].child[(x >> i) & 1];
            --nodes_[v].count;
        }
        return true;
    }

    // 現在の全要素を x と XOR する。以後挿入する値には影響しない。
    void xor_all(long x) {
        assert(x >= 0 && (x >> B) == 0);
        mask_ ^= x;
    }

    // 現在の各要素 y について、1 引数は y < upper、2 引数は (y ^ xor_mask) < upper となる個数。
    // 追加の XOR はこの問い合わせだけに適用する。upper は long 全域、重複も数える。
    int count_less(long upper) const { return count_less(upper, 0); }

    int count_less(long upper, long xor_mask) const {
        assert(xor_mask >= 0 && (xor_mask >> B) == 0);
        if (upper <= 0) return 0;
        if ((upper >> B) != 0) return size();
        long mask = mask_ ^ xor_mask;
        int v = 0, res = 0;
        for (int i = B - 1; i >= 0 && v != -1; --i) {
            int zero = (mask >> i) & 1, b = (upper >> i) & 1;
            if (b) res += subtree_size(nodes_[v].child[zero]);
            v = nodes_[v].child[zero ^ b];
        }
        return res;
    }

    // 各要素と x の XOR のうち、小さい方から k 番目の値。範囲外なら -1。
    long kth_smallest(int k, long x = 0) const {
        assert(x >= 0 && (x >> B) == 0);
        if (k < 0 || k >= size()) return -1;
        x ^= mask_;
        int v = 0;
        long res = 0;
        for (int i = B - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            int n = subtree_size(nodes_[v].child[b]);
            if (k >= n) {
                k -= n;
                res |= 1L << i;
                b ^= 1;
            }
            v = nodes_[v].child[b];
        }
        return res;
    }

    // XOR の最小値・最大値。空なら -1。
    long min_xor(long x) const { return kth_smallest(0, x); }
    long max_xor(long x) const { return kth_smallest(size() - 1, x); }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << kth_smallest(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Node {
        int child[2] = {-1, -1};
        int count = 0;
    };
    std::vector<Node> nodes_{Node{}};
    long mask_ = 0;

    int subtree_size(int v) const { return v == -1 ? 0 : nodes_[v].count; }
};
