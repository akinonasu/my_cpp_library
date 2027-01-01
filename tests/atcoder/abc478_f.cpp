#include "algorithm/previous_greater_indices.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> q(n);
    for (int& x : q) std::cin >> x;

    // 自分より大きい頂点が最後に選ばれた時点以降、かつ自分より前から親を選ぶ。
    // 親は必ず前に現れるので木になり、選択は独立。
    auto prev = previous_greater_indices(q);
    mint ans = 1;
    for (int i = 1; i < n; ++i) ans *= i - std::max(0, prev[i]);
    std::cout << ans << '\n';
}
