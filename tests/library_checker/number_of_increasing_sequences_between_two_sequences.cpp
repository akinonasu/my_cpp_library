#include "math/count_nondecreasing_sequences.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> lower(n), upper(n);
    for (auto& x : lower) std::cin >> x;
    for (auto& x : upper) std::cin >> x;
    std::cout << count_nondecreasing_sequences(lower, upper) << '\n';
}
