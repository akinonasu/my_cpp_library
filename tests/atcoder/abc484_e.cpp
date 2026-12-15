#include "data_structure/ordered_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long l, r;
    std::cin >> n >> l >> r;
    OrderedMultiset<long> prefixes;
    prefixes.insert(0);
    long sum = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        long x;
        std::cin >> x;
        sum += x;
        // l <= sum - s <= r を満たす過去の累積和 s を、重複も含めて数える。
        // 今の累積和は後から入れ、空区間を除く。
        ans += prefixes.count_le(sum - l) - prefixes.order_of_key(sum - r);
        prefixes.insert(sum);
    }
    std::cout << ans << '\n';
}
