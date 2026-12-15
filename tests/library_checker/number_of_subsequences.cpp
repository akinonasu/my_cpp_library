#include <iostream>
#include <vector>
#include "string/subsequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::cout << count_distinct_subsequences(a, 998244353) << '\n';
}
