#include "algorithm/prefix_sums.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    auto ones = prefix_sums<int>(n, [&](int i) { return s[i] == '1'; });
    auto twos = prefix_sums<int>(n, [&](int i) { return s[i] == '2'; });
    std::vector<int> slash;
    for (int i = 0; i < n; ++i) if (s[i] == '/') slash.push_back(i);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        --l;  // [l, r)
        auto first = std::lower_bound(slash.begin(), slash.end(), l);
        auto last = std::lower_bound(first, slash.end(), r);
        auto left = [&](int p) { return ones[p] - ones[l]; };
        auto right = [&](int p) { return twos[r] - twos[p + 1]; };
        // / を右へ動かすと左の 1 は減らず、右の 2 は増えない。逆転境界の両側だけでよい。
        auto mid = std::partition_point(first, last, [&](int p) { return left(p) < right(p); });
        auto score = [&](int p) { return 1 + 2 * std::min(left(p), right(p)); };
        int ans = 0;
        if (mid != last) ans = score(*mid);
        if (mid != first) ans = std::max(ans, score(*(mid - 1)));
        std::cout << ans << '\n';
    }
}
