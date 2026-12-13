#include "data_structure/segtree/dual_segtree.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

constexpr long mod = 998244353;
struct Affine { long a, b; };
long mapping(Affine f, long x) { return (f.a * x + f.b) % mod; }
Affine composition(Affine f, Affine g) {
    return {f.a * g.a % mod, (f.a * g.b + f.b) % mod};
}
Affine id() { return {1, 0}; }
using Tree = DualSegTree<long, Affine, mapping, composition, id>;

int main() {
    Tree empty;
    empty.apply(0, 0, {5, 2});
    assert(empty.size() == 0);
    Tree t(4, 1);
    t.apply(0, 4, {2, 3});
    t.apply(1, 3, {3, 1});
    t.apply(0, 4, {1, 1});
    t.set(2, 0);
    t.apply(3, {0, 42});
    assert(t.get(0) == 6 && t.get(1) == 17 && t.get(2) == 0 && t.get(3) == 42);
    t.dump();

    std::mt19937 rng(20261214);
    for (int n = 1; n <= 100; ++n) {
        std::vector<long> a(n);
        for (long& x : a) x = rng() % mod;
        Tree tree(a);
        const Tree& view = tree;
        for (int step = 0; step < 900; ++step) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            if (step % 11 == 0) l = 0, r = n;
            int p = int(rng() % n);
            Affine f{long(rng() % 5), long(rng() % mod)};
            int op = int(rng() % 6);
            if (op == 0) {
                tree.set(p, f.b);
                a[p] = f.b;
            } else if (op == 1) {
                tree.apply(p, f);
                a[p] = mapping(f, a[p]);
            } else {
                tree.apply(l, r, f);
                for (int j = l; j < r; ++j) a[j] = mapping(f, a[j]);
            }
            for (int j = 0; j < n; ++j) assert(view.get(j) == a[j]);
        }
    }

    Tree large(200000);
    for (int i = 0; i < 200000; ++i) large.apply(i, 200000, {1, 1});
    for (int i = 0; i < 200000; ++i) assert(large.get(i) == i + 1);
}
