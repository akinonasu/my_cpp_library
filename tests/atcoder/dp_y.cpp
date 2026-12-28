#include "math/count_monotone_paths_avoiding.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    int h, w, n;
    std::cin >> h >> w >> n;
    std::vector<std::pair<int, int>> blocked(n);
    for (auto& [r, c] : blocked) {
        std::cin >> r >> c;
        --r;
        --c;
    }
    std::cout << count_monotone_paths_avoiding<mint1000000007>(h, w, blocked) << '\n';
}
