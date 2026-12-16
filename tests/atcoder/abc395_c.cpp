#include "algorithm/range_min_equal_distance.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 配列全体で等しい値の最短の添字差を求め、両端を含む区間の長さに直す。
    int gap = range_min_equal_distance(a, {{0, n}})[0];
    std::cout << (gap == -1 ? -1 : gap + 1) << '\n';
}
