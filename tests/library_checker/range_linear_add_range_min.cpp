#include "data_structure/range_linear_add_range_min.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    RangeLinearAddRangeMin seg(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            long b, c;
            std::cin >> b >> c;
            seg.apply(l, r, b, c);
        } else {
            std::cout << seg.prod(l, r) << '\n';
        }
    }
}
