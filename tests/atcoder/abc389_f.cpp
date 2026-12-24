#include "data_structure/segtree/lazy_segtree.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    // 初期レート順に現在値を持つ。対象者は 1 だけ上がるので、順序は逆転しない。
    std::vector<int> initial(500000);
    std::iota(initial.begin(), initial.end(), 1);
    RangeAddMax<int> ratings(initial);
    while (n--) {
        int l, r;
        std::cin >> l >> r;
        // 初めて l 以上になる位置から、初めて r を超える位置の直前までを一括更新。
        int first = ratings.first_at_least(0, ratings.size(), l);
        int last = ratings.first_at_least(0, ratings.size(), long(r) + 1);
        ratings.apply(first, last, 1);
    }

    int q;
    std::cin >> q;
    while (q--) {
        int x;
        std::cin >> x;
        std::cout << ratings.get(x - 1) << '\n';
    }
}
