#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::pair<int, int>> ranges(k);
    for (auto& [l, r] : ranges) std::cin >> l >> r;
    std::vector<mint> diff(n + 1);
    diff[0] = 1;
    diff[1] = -1;
    mint cur = 0;
    for (int i = 0; i < n; ++i) {
        cur += diff[i];
        // 位置 i に来る通り数を、次の位置の区間へ差分加算する。
        for (auto [l, r] : ranges) {
            if (i + l >= n) continue;
            diff[i + l] += cur;
            diff[std::min(n, i + r + 1)] -= cur;
        }
    }
    std::cout << cur.val() << '\n';
}
