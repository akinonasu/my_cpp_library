#include "string/periodicity/enumerate_runs.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    auto runs = enumerate_runs(s);
    std::cout << runs.size() << '\n';
    for (auto [p, l, r] : runs) std::cout << p << ' ' << l << ' ' << r << '\n';
}
