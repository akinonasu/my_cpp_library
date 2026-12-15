#include "data_structure/segtree/sortable_segtree.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

std::string op(const std::string& a, const std::string& b) { return a + b; }
std::string e() { return {}; }

using Tree = SortableSegTree<std::string, op, e>;
using Array = std::vector<std::pair<int, std::string>>;

void check(const Tree& seg, const Array& a) {
    int n = int(a.size());
    assert(seg.size() == n);
    for (int i = 0; i < n; ++i) assert(seg.get(i) == a[i]);
    for (int l = 0; l <= n; ++l) {
        std::string want;
        for (int r = l; r <= n; ++r) {
            if (l < r) want += a[r - 1].second;
            assert(seg.prod(l, r) == want);
        }
        if (l == 0) assert(seg.all_prod() == want);
    }
}

void reorder(Array& a, int l, int r, bool desc) {
    std::sort(a.begin() + l, a.begin() + r);
    if (desc) std::reverse(a.begin() + l, a.begin() + r);
}

int main() {
    Tree empty({});
    empty.sort(0, 0);
    check(empty, {});
    Tree seg({{1, "a"}, {3, "b"}, {0, "c"}});
    seg.sort(0, 3, true);
    seg.set(1, -1, "d");
    seg.set(1, -1, "e"); // 同じ位置ならキーを維持してよい。
    seg.set(2, 1, "f");  // もう列内にないキーを再利用できる。
    seg.sort(1, 3, true);
    check(seg, {{3, "b"}, {1, "f"}, {-1, "e"}});

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    seg.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[(3,b) (1,f) (-1,e)]\n");
#else
    assert(out.str().empty());
#endif

    // 符号境界をまたぐ全順列で区間の向きと積の順序を確かめる。
    Array v{{INT_MIN, "a"}, {-1, "b"}, {0, "c"}, {1, "d"}, {INT_MAX, "e"}};
    do {
        Tree t(v);
        check(t, v);
        for (int l = 0; l <= 5; ++l) {
            for (int r = l; r <= 5; ++r) {
                for (bool desc : {false, true}) {
                    Tree copy = t;
                    Array a = v;
                    copy.sort(l, r, desc);
                    reorder(a, l, r, desc);
                    check(copy, a);
                }
            }
        }
    } while (std::next_permutation(v.begin(), v.end()));

    // 分割・再併合、昇降順の切り替え、途中の一点更新を単純な配列で照合。
    std::mt19937 rng(49);
    unsigned serial = 0;
    auto key = [&]() { return int(++serial * 2654435761u); };
    auto value = [&]() { return std::string(1, char('a' + rng() % 26)); };
    for (int n : {1, 2, 7, 32, 83, 130}) {
        Array a(n);
        for (auto& x : a) x = {key(), value()};
        Tree t(a);
        for (int q = 0; q < 3000; ++q) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (q % 13 == 0) l = 0, r = n;
            if (rng() % 4 == 0) {
                int i = rng() % n;
                a[i] = {key(), value()};
                t.set(i, a[i].first, a[i].second);
            } else {
                bool desc = rng() % 2 != 0;
                t.sort(l, r, desc);
                reorder(a, l, r, desc);
            }
            std::string want;
            for (int i = l; i < r; ++i) want += a[i].second;
            assert(t.prod(l, r) == want);
            if (q % 100 == 0) check(t, a);
        }
        check(t, a);
    }
}
