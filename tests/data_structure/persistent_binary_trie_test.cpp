#include "data_structure/binary_trie/persistent_binary_trie.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

template <int B>
void check(const PersistentBinaryTrie<B>& t, int l, int r, std::vector<long> a, long x) {
    int n = int(a.size());
    assert(t.size(r) - t.size(l) == n);
    assert(t.count(l, r, x) == std::count(a.begin(), a.end(), x));
    for (long& y : a) y ^= x;
    std::sort(a.begin(), a.end());
    assert(t.min_xor(l, r, x) == (n ? a.front() : -1));
    assert(t.max_xor(l, r, x) == (n ? a.back() : -1));
    for (int k = -1; k <= n; ++k)
        assert(t.kth_smallest(l, r, k, x) == (0 <= k && k < n ? a[k] : -1));
}

int main() {
    PersistentBinaryTrie<> t;
    assert(t.versions() == 1 && t.size(0) == 0);
    check(t, 0, 0, {}, LONG_MAX);
    int v1 = t.insert(0, LONG_MAX);
    int v2 = t.insert(v1, 0);
    int v3 = t.insert(v2, LONG_MAX);
    int v4 = t.insert(0, 0);  // 分岐した版。版 4 は版 3 の部分多重集合。
    int v5 = t.insert(v4, LONG_MAX);
    assert(t.versions() == 6 && t.count(v1, v3, -1) == 0);
    check(t, v4, v3, {LONG_MAX, LONG_MAX}, 0);
    check(t, v5, v2, {}, 1);
    check(t, v1, v3, {0, LONG_MAX}, LONG_MAX);
    check(t, 0, v1, {LONG_MAX}, 1L << 62);
    assert(t.kth_smallest(0, v3, 1) == LONG_MAX);
    t.dump();

    PersistentBinaryTrie<1> bit;
    bit.insert(0, 0);
    bit.insert(1, 1);
    assert(bit.count(0, 2, 2) == 0);
    check(bit, 0, 2, {0, 1}, 1);

    // 先頭からの各版を作り、全区間と全マスクで XOR の全順位・個数を照合。
    std::mt19937_64 rng(781);
    PersistentBinaryTrie<4> small;
    std::vector<long> a;
    for (int i = 0; i < 40; ++i) {
        a.push_back(rng() % 16);
        small.insert(i, a.back());
    }
    for (int l = 0; l <= 40; ++l)
        for (int r = l; r <= 40; ++r)
            for (long x = 0; x < 16; ++x)
                check(small, l, r, {a.begin() + l, a.begin() + r}, x);

    // 任意の過去版から分岐を繰り返し、挿入後も古い版が変化しないことを確認。
    PersistentBinaryTrie<> branch;
    std::vector<int> parent{0};
    std::vector<long> key{0};
    for (int i = 1; i <= 5000; ++i) {
        parent.push_back(rng() % i);
        key.push_back(rng() % 2 ? long(rng() & LONG_MAX) : long(rng() % 4));
        int v = branch.insert(parent[i], key[i]);
        assert(v == i);
    }
    for (int i = 0; i < 10000; ++i) {
        int r = rng() % branch.versions(), l = r;
        int n = rng() % (branch.size(r) + 1);
        std::vector<long> values;
        for (int j = 0; j < n; ++j) {
            values.push_back(key[l]);
            l = parent[l];
        }
        check(branch, l, r, values, i % 2 ? long(rng() & LONG_MAX) : key[r]);
    }

    PersistentBinaryTrie<17> large;
    for (int i = 0; i < 100000; ++i) large.insert(i, i);
    assert(large.size(100000) == 100000 && large.kth_smallest(123, 90000, 456) == 579);
    assert(large.max_xor(0, 100000, 131071) == 131071);
}
