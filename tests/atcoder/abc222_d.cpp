#include "math/count_nondecreasing_sequences.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> lower(n), upper(n);
    for (int& x : lower) std::cin >> x;
    for (int& x : upper) std::cin >> x;

    // 各位置の条件 a[i] <= c[i] <= b[i] を半開区間 [a[i], b[i]+1) に直す。
    for (int& x : upper) ++x;
    std::cout << count_nondecreasing_sequences(lower, upper).val() << '\n';
}
