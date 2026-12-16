#include "algorithm/previous_greater_indices.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 左で最も近い、自分より背の高い人。見つかったときだけ 1 始まりに直す。
    for (int j : previous_greater_indices(a)) std::cout << (j == -1 ? -1 : j + 1) << '\n';
}
