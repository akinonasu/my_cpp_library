#include "data_structure/binary_trie.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <initializer_list>
#include <random>
#include <vector>

template <int B>
void check(const BinaryTrie<B>& trie, std::vector<long> values, long upper, long mask) {
    int n = int(values.size());
    assert(trie.size() == n && trie.empty() == (n == 0));
    assert(trie.count_less(upper, mask) == std::count_if(values.begin(), values.end(), [&](long x) { return (x ^ mask) < upper; }));
    assert(trie.count_less(upper) == std::count_if(values.begin(), values.end(), [&](long x) { return x < upper; }));
    assert(trie.count_less(upper, 0) == trie.count_less(upper));

    // 問い合わせ後に元の要素がすべて保たれていることを確認。
    std::sort(values.begin(), values.end());
    assert(trie.size() == n);
    for (int k = 0; k < n; ++k)
        assert(trie.kth_smallest(k) == values[k]);
    assert(trie.kth_smallest(-1) == -1 && trie.kth_smallest(n) == -1);

    for (long& x : values) x ^= mask;
    std::sort(values.begin(), values.end());
    assert(trie.min_xor(mask) == (n ? values.front() : -1));
    assert(trie.max_xor(mask) == (n ? values.back() : -1));
}

template <int B>
void random_check(std::mt19937_64& rng) {
    constexpr long max_key = B == 63 ? LONG_MAX : long((1UL << B) - 1);
    BinaryTrie<B> trie;
    std::vector<long> values;
    auto key = [&]() { return long(rng() & max_key); };
    for (int i = 0; i < 2500; ++i) {
        int op = int(rng() % 5);
        long x = rng() % 2 ? key() : long(rng() % 4) & max_key;
        if (op == 0 && values.size() < 100) {
            trie.insert(x);
            values.push_back(x);
        } else if (op == 1 && !values.empty()) {
            int k = int(rng() % values.size());
            x = values[k];
            bool erased = trie.erase(x);
            assert(erased);
            values.erase(values.begin() + k);
        } else if (op == 2) {
            auto it = std::find(values.begin(), values.end(), x);
            bool erased = trie.erase(x);
            assert(erased == (it != values.end()));
            if (erased) values.erase(it);
        } else if (op == 3) {
            trie.xor_all(x);
            for (long& v : values) v ^= x;
        }
        long upper = key();
        if (i % 7 == 0) upper = LONG_MIN;
        if (i % 7 == 1) upper = LONG_MAX;
        if (i % 7 == 2) upper = 0;
        if (i % 7 == 3) upper = 1;
        if (i % 7 == 4 && B < 63) upper = long(1UL << B);
        check(trie, values, upper, key());
        assert(trie.count(x) == std::count(values.begin(), values.end(), x));
    }
}

int main() {
    assert(BinaryTrie(std::vector<long>{}).empty());
    BinaryTrie<4> initial(std::vector<int>{0, 15, 15});
    check(initial, {0, 15, 15}, 12, 3);
    initial.xor_all(3);
    assert(initial.erase(12));
    check(initial, {3, 12}, 5, 1);

    BinaryTrie<> full;
    check(full, {}, LONG_MAX, LONG_MAX);
    full.insert(0);
    full.insert(LONG_MAX);
    full.insert(LONG_MAX);
    full.insert(1L << 62);
    std::vector<long> values{0, LONG_MAX, LONG_MAX, 1L << 62};
    for (long upper : {LONG_MIN, -1L, 0L, 1L, 1L << 62, LONG_MAX}) {
        check(full, values, upper, LONG_MAX);
        check(full, values, upper, 0);
    }
    assert(full.count_less(LONG_MAX, LONG_MAX) == 3);
    full.xor_all(LONG_MAX);
    assert(full.count_less(1, LONG_MAX) == 1);
    assert(full.count_less(1) == 2);

    // 小さい幅では全ての一括マスク・検索マスク・しきい値を取る。
    for (long global = 0; global < 16; ++global) {
        BinaryTrie<4> small;
        std::vector<long> a{0, 1, 1, 3, 7, 8, 12, 15, 15, 15};
        for (long x : a) small.insert(x);
        small.xor_all(global);
        for (long& x : a) x ^= global;
        for (long mask = 0; mask < 16; ++mask)
            for (long upper = -1; upper <= 17; ++upper)
                check(small, a, upper, mask);
    }

    std::mt19937_64 rng(817451);
    random_check<1>(rng);
    random_check<4>(rng);
    random_check<30>(rng);
    random_check<63>(rng);
    full.dump();
}
