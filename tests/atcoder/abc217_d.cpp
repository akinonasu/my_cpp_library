#include "data_structure/ordered_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int length, q;
    std::cin >> length >> q;
    OrderedSet<int> cuts;
    // 木材の両端も切れ目に含めると、x の左右に必ず切れ目がある。
    cuts.insert(0);
    cuts.insert(length);
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) {
            cuts.insert(x);
        } else {
            int left = cuts.prev_lt(x).second;
            int right = cuts.upper_bound(x).second;
            std::cout << right - left << '\n';
        }
    }
}
