#include "data_structure/ordered_set.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    OrderedSet<std::pair<int, int>> s;
    s.reserve(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        s.insert({a[i], i});
    }
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            int k, v;
            std::cin >> k >> v;
            if (a[k] == v) continue;
            s.erase({a[k], k});
            a[k] = v;
            s.insert({v, k});
        } else {
            int l, r, x;
            std::cin >> l >> r >> x;
            // 値が x で添字が [l, r) にある組だけを順位の差で数える。
            std::cout << s.order_of_key({x, r}) - s.order_of_key({x, l}) << '\n';
        }
    }
}
