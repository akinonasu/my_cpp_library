#include "data_structure/interval_overlap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    IntervalOverlap reservations;
    reservations.reserve(n);
    for (int i = 0; i < n; ++i) {
        long l, r;
        std::cin >> l >> r;
        reservations.add(l, r);
    }
    reservations.build();

    while (q--) {
        long s, e;
        std::cin >> s >> e;
        // 一度でも予約と重なる部屋を引く。半開区間なので端点で接するだけなら空室。
        std::cout << n - reservations.intersect_count(s, e) << '\n';
    }
}
