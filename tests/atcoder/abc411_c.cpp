#include "data_structure/interval_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    IntervalSet<int> black;
    while (q--) {
        int x;
        std::cin >> x;
        --x;
        // 隣り合う黒マスは自動でまとまり、途中を消すと区間が分かれる。
        if (black.contains(x)) {
            black.erase(x);
        } else {
            black.insert(x);
        }
        std::cout << black.size() << '\n';
    }
}
