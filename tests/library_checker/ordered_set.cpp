#include "data_structure/ordered_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    OrderedSet<int> s;
    s.reserve(n + q);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        s.insert(x);
    }
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 0) {
            s.insert(x);
        } else if (type == 1) {
            s.erase(x);
        } else if (type == 2) {
            // 問題での順位は 1 始まり、kth は 0 始まり。
            std::cout << (x <= s.size() ? s.kth(x - 1) : -1) << '\n';
        } else if (type == 3) {
            std::cout << s.count_le(x) << '\n';
        } else {
            auto [found, value] = type == 4 ? s.prev_le(x) : s.lower_bound(x);
            std::cout << (found ? value : -1) << '\n';
        }
    }
}
