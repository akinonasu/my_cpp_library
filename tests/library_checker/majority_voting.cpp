#include "data_structure/dynamic_range_majority.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    DynamicRangeMajority rm(a);
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 0) {
            rm.set(x, y);
        } else {
            int i = rm.query(x, y);
            std::cout << (i == -1 ? -1 : rm.get(i)) << '\n';
        }
    }
}
