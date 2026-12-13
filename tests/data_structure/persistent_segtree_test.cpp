#include "data_structure/segtree/persistent_segtree.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using Sum = PersistentSegTree<long, std::plus<long>{}, [] { return 0L; }>;
using Concat = PersistentSegTree<std::string, std::plus<std::string>{}, [] { return std::string{}; }>;

int main() {
    Sum empty;
    assert(empty.size() == 0 && empty.versions() == 1 && empty.all_prod(0) == 0);
    assert(empty.prod(0, 0, 0) == 0);
    Sum huge(INT_MAX);
    int a = huge.set(0, INT_MAX - 1, 5);
    int b = huge.set(a, 0, -7);
    int c = huge.set(0, 0, 9);
    assert(huge.get(a, 0) == 0 && huge.get(b, INT_MAX - 1) == 5);
    assert(huge.all_prod(b) == -2 && huge.all_prod(c) == 9 && huge.all_prod(0) == 0);
    assert(huge.prod(b, 1, INT_MAX) == 5 && huge.prod(b, INT_MAX, INT_MAX) == 0);

    Concat text(std::vector<std::string>{"A", "B", "C", "D", "E"});
    int v1 = text.set(0, 2, "x");
    int v2 = text.set(0, 0, "y");
    int v3 = text.set(v1, 4, "z");
    assert(text.prod(0, 1, 5) == "BCDE");
    assert(text.prod(v1, 1, 4) == "BxD" && text.all_prod(v2) == "yBCDE");
    assert(text.all_prod(v3) == "ABxDz" && text.prod(v3, 3, 3).empty());
    text.dump();

    std::mt19937 rng(20261213);
    for (int n = 1; n <= 60; ++n) {
        std::vector<std::vector<long>> ref(1, std::vector<long>(n));
        for (long& x : ref[0]) x = long(rng() % 2001) - 1000;
        Sum tree(ref[0]);
        for (int i = 0; i < 600; ++i) {
            int v = int(rng() % ref.size()), p = int(rng() % n);
            long x = long(rng() % 2001) - 1000;
            auto next = ref[v];
            next[p] = x;
            int id = tree.set(v, p, x);
            ref.push_back(next);
            assert(id == i + 1 && tree.versions() == i + 2);
            for (int q : {0, v, id, int(rng() % ref.size())}) {
                int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
                if (l > r) std::swap(l, r);
                assert(tree.prod(q, l, r) == std::accumulate(ref[q].begin() + l, ref[q].begin() + r, 0L));
                assert(tree.all_prod(q) == std::accumulate(ref[q].begin(), ref[q].end(), 0L));
                assert(tree.get(q, p) == ref[q][p]);
            }
        }
    }
}
