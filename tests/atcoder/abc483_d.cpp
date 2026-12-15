#include "data_structure/swag.hpp"

#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 区間の移動量と、始点から見た最小・最大座標。後半は前半の終点から歩く。
    struct Walk {
        long sum, lo, hi;
    };
    auto step = [](long x) { return Walk{x, std::min(0L, x), std::max(0L, x)}; };
    auto join = [](Walk a, Walk b) {
        return Walk{a.sum + b.sum, std::min(a.lo, a.sum + b.lo), std::max(a.hi, a.sum + b.hi)};
    };
    auto empty = [] { return Walk{0, 0, 0}; };

    int n;
    std::cin >> n;
    AggregateDeque<Walk, join, empty> right;
    for (int i = 0; i < n; ++i) {
        long x;
        std::cin >> x;
        right.push_back(step(x));
    }

    Walk left = empty(), original = right.prod();
    long ans = original.hi - original.lo + 1;
    while (!right.empty()) {
        // 先頭の 1 手だけ反転して試し、元の向きで左側に移す。
        long x = right.front().sum;
        right.pop_front();
        Walk path = join(join(left, step(-x)), right.prod());
        ans = std::max(ans, path.hi - path.lo + 1);
        left = join(left, step(x));
    }
    std::cout << ans << '\n';
}
