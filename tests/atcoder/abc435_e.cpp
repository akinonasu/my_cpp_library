#include "data_structure/interval_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    IntervalSet<int> white;
    white.insert(0, n);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        // 1 始まりの閉区間 [l, r] を 0 始まりの [l - 1, r) に直し、白い部分だけ取り除く。
        white.erase(l - 1, r);
        std::cout << white.total_length() << '\n';
    }
}
