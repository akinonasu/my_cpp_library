#include "algorithm/inversion_num.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    long inv = inversion_number(a);
    for (int x : a) {
        std::cout << inv << '\n';
        // 先頭の x を末尾へ：小さい x 個との転倒が消え、大きい n-1-x 個との転倒が生まれる。
        inv += n - 1 - 2L * x;
    }
}
