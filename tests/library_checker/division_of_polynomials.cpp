#include <iostream>
#include <vector>
#include "math/polynomial/polynomial_division.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int& v : a) std::cin >> v;
    for (int& v : b) std::cin >> v;
    auto [q, r] = polynomial_divmod(a, b);
    std::cout << q.size() << ' ' << r.size() << '\n';
    auto print = [](const std::vector<int>& f) {
        for (int i = 0; i < int(f.size()); ++i) {
            if (i) std::cout << ' ';
            std::cout << f[i];
        }
        std::cout << '\n';
    };
    print(q);
    print(r);
}
