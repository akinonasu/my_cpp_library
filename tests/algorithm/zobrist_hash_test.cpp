#include "algorithm/zobrist_hash.hpp"

#include <cassert>
#include <vector>

void check(const std::vector<int>& a) {
    constexpr unsigned long seed = 123;
    int n = int(a.size());
    zobrist::RangeZobristXor parity(a, seed);
    zobrist::RangeZobristMultiset multiset(a, seed);
    assert(parity.size() == n);
    assert(multiset.size() == n);

    // 空区間・先頭・末尾を含む全区間を、1 要素ずつ追加した結果と照合する。
    for (int l = 0; l <= n; ++l) {
        zobrist::ZobristSet x(seed);
        zobrist::ZobristMultiset m(seed);
        for (int r = l; r <= n; ++r) {
            assert(parity.query(l, r) == x.hash());
            assert(multiset.query(l, r) == m.hash());
            if (r < n) {
                x.toggle(a[r]);
                m.add(a[r]);
            }
        }
    }
}

int main() {
    assert(zobrist::RangeZobristXor().query(0, 0) == 0);
    assert(zobrist::RangeZobristMultiset().query(0, 0) == 0);
    check({});
    check({7});
    check({1, 2, 1, 1, -3, 0, 2});

    std::vector<int> a{1, 2, 2, 1};
    zobrist::RangeZobristXor parity(a, 123);
    zobrist::RangeZobristMultiset multiset(a, 123);
    assert(!parity.same(0, 1, 1, 2));
    assert(!multiset.same(0, 1, 1, 2));
    assert(parity.same(0, 2, 2, 4));
    assert(multiset.same(0, 2, 2, 4));
    assert(parity.same(1, 3, 0, 0));
    assert(!multiset.same(1, 3, 0, 0));
}
