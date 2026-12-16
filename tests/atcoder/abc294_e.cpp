#include "utility/util.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long l;
    int n, m;
    std::cin >> l >> n >> m;
    std::vector<std::pair<int, long>> a(n), b(m);
    for (auto& [v, len] : a) std::cin >> v >> len;
    for (auto& [v, len] : b) std::cin >> v >> len;

    // 上下とも値が変わらない区間ごとに、等しければその長さを足す。
    long ans = 0;
    run_length_zip(a, b, [&](int x, int y, long len) {
        if (x == y) ans += len;
    });
    std::cout << ans << '\n';
}
