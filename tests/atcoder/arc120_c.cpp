#include "algorithm/adjacent_swap_distance.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;

    // 各項に添字を足すと、交換後の +1 と -1 が打ち消されて単なる隣接交換になる。
    for (int i = 0; i < n; ++i) {
        a[i] += i;
        b[i] += i;
    }
    std::cout << adjacent_swap_distance(a, b) << '\n';
}
