#include "data_structure/segtree/segtree.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <vector>

// operator<< のない要素でも集計と dump() が使える。
struct Opaque {
    int value;
};

Opaque add(Opaque a, Opaque b) { return {a.value + b.value}; }
Opaque zero() { return {0}; }

int main() {
    using Tree = SegTree<Opaque, add, zero>;
    Tree tree(3);
    tree.set(0, {4});
    tree.set(2, {-1});
    RangeSum<int> sums(std::vector<int>{4, 2, 1});
    sums.set(2, -1);

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    Tree().dump();
    tree.dump();
    RangeSum<int>().dump();
    sums.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "SegTree (n=0)\nSegTree (n=3)\n"
                        "SegTree (n=0): []\nSegTree (n=3): [4, 2, -1]\n");
#else
    assert(out.str().empty());
#endif
    assert(tree.prod(0, 3).value == 3 && sums.all_prod() == 5);
}
