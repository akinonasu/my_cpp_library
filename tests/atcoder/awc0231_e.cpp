#include "data_structure/segtree/segtree.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::string s;
    std::cin >> n >> k >> s;
    std::vector<int> h(n + 1, n);
    for (int i = 0; i < n; ++i) h[i + 1] = h[i] + (s[i] == '(' ? 1 : -1);
    RangeMin<int> mn(h);
    RangeMax<int> mx(h);
    std::vector<std::vector<int>> pos(2 * n + 1);
    for (int i = 0; i <= n; ++i) pos[h[i]].push_back(i);

    long ans = 0;
    for (int l = 0; l < n; ++l) {
        // 深さが負になるか K を超える直前までが候補。深さ K に一度届く必要もある。
        int bad = mn.max_right(l + 1, [&](int v) { return v >= h[l]; });
        int over = mx.first_at_least(l + 1, bad, h[l] + k + 1);
        int hit = mx.first_at_least(l + 1, over, h[l] + k);
        // 開始時と同じ深さの終点を [hit, over) から数える。
        const auto& p = pos[h[l]];
        ans += std::lower_bound(p.begin(), p.end(), over) - std::lower_bound(p.begin(), p.end(), hit);
    }
    std::cout << ans << '\n';
}
