#include "data_structure/segtree/retroactive_range_extreme.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <random>
#include <vector>

int main() {
    RetroactiveRangeExtreme empty(0, 0);
    assert(empty.size() == 0);
    empty.erase(empty.add(0, 0, 5));

    const std::vector<long> a{1, 7, 2};
    RetroactiveRangeExtreme tree(a);
    const auto& view = tree;
    int x = tree.add(0, 2, 8L);
    int y = tree.add(1, 3, 9L);
    int z = tree.add(0, 2, 8L);
    assert(x == 0 && y == 1 && z == 2);
    tree.erase(y);
    tree.erase(x);
    assert(view.get(0) == 8 && view.get(1) == 8 && view.get(2) == 2);
    tree.dump();
    tree.erase(z);
    for (int i = 0; i < tree.size(); ++i) assert(view.get(i) == a[i]);

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    RetroactiveRangeExtreme mn(1, hi, std::greater<long>{});
    int id = mn.add(0, 1, lo);
    assert(mn.get(0) == lo);
    mn.erase(id);
    assert(mn.get(0) == hi);

    std::mt19937 rng(342);
    for (int n = 1; n <= 35; ++n) {
        std::vector<int> initial(n);
        for (int& v : initial) v = int(rng() % 21) - 10;
        RetroactiveRangeExtreme mx(initial);
        RetroactiveRangeExtreme min_tree(initial, std::greater<int>{});
        struct Change {
            int l, r, x;
        };
        std::vector<Change> changes;
        std::vector<int> active;
        for (int step = 0; step < 500; ++step) {
            if (active.empty() || rng() % 2) {
                int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
                if (l > r) std::swap(l, r);
                int v = int(rng() % 21) - 10;
                int i = mx.add(l, r, v), j = min_tree.add(l, r, v);
                assert(i == int(changes.size()) && i == j);
                changes.push_back({l, r, v});
                active.push_back(i);
            } else {
                int i = rng() % active.size();
                mx.erase(active[i]);
                min_tree.erase(active[i]);
                active[i] = active.back();
                active.pop_back();
            }
            for (int p = 0; p < n; ++p) {
                int low = initial[p], high = initial[p];
                for (int i : active) {
                    auto [l, r, v] = changes[i];
                    if (l <= p && p < r) {
                        low = std::min(low, v);
                        high = std::max(high, v);
                    }
                }
                assert(mx.get(p) == high && min_tree.get(p) == low);
            }
        }
    }

    // まとめて取り消した後に初めて照会する。
    RetroactiveRangeExtreme many(4, -1);
    for (int i = 0; i < 10000; ++i) many.add(0, 4, i);
    for (int i = 1; i < 10000; ++i) many.erase(i);
    assert(many.get(2) == 0);
    many.erase(0);
    assert(many.get(3) == -1);
}
