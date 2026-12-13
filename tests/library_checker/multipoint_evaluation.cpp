#include "math/polynomial/multipoint_evaluation.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> f(n), x(m);
    for (int& v : f) std::cin >> v;
    for (int& v : x) std::cin >> v;
    auto y = multipoint_evaluation(f, x);
    for (int i = 0; i < m; ++i) std::cout << y[i] << (i + 1 == m ? '\n' : ' ');
}
