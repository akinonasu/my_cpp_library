#include "math/convolution/convolution.hpp"

#include <iostream>
#include <map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    if (n == 0) {
        std::cout << "1\n";
        return 0;
    }
    std::multimap<int, std::vector<int>> polys;
    for (int i = 0; i < n; ++i) {
        int d;
        std::cin >> d;
        auto it = polys.emplace(d, std::vector<int>(d + 1));
        for (int& x : it->second) std::cin >> x;
    }
    // 次数の小さい 2 本から順に掛け、大きな多項式との畳み込みを繰り返さない。
    while (polys.size() > 1) {
        auto a = polys.extract(polys.begin());
        auto b = polys.extract(polys.begin());
        polys.emplace(a.key() + b.key(), convolution(a.mapped(), b.mapped()));
    }
    const auto& f = polys.begin()->second;
    for (int i = 0; i < int(f.size()); ++i) std::cout << f[i] << (i + 1 == int(f.size()) ? '\n' : ' ');
}
