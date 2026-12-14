#include "data_structure/segtree/retroactive_range_extreme.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    RetroactiveRangeExtreme tree(a);
    std::cin >> q;
    std::vector<int> ids(q);
    for (int i = 0; i < q; ++i) {
        int type, p;
        std::cin >> type >> p;
        --p;
        if (type == 1) {
            int r;
            long x;
            std::cin >> r >> x;
            ids[i] = tree.add(p, r, x);
        } else if (type == 2) {
            tree.erase(ids[p]);
        } else {
            std::cout << tree.get(p) << '\n';
        }
    }
}
