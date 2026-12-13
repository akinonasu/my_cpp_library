#include <iostream>
#include <vector>
#include "math/polynomial/multipoint_evaluation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> x(n), y(n);
    for (int& v : x) std::cin >> v;
    for (int& v : y) std::cin >> v;
    auto f = polynomial_interpolation(x, y);
    for (int i = 0; i < n; ++i) std::cout << f[i] << (i + 1 == n ? '\n' : ' ');
}
