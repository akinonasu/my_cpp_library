#include "data_structure/ordered_set.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::string t;
    std::cin >> n >> q >> t;
    OrderedSet<int> s;
    s.reserve(n);
    for (int i = 0; i < n; ++i) {
        if (t[i] == '1') s.insert(i);
    }
    while (q--) {
        int type, k;
        std::cin >> type >> k;
        if (type == 0) {
            s.insert(k);
        } else if (type == 1) {
            s.erase(k);
        } else if (type == 2) {
            std::cout << s.contains(k) << '\n';
        } else {
            // どちらの向きも k 自身を含めて探す。
            auto [found, value] = type == 3 ? s.lower_bound(k) : s.prev_le(k);
            std::cout << (found ? value : -1) << '\n';
        }
    }
}
