#include "algorithm/two_pointers.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 開始位置の偶奇ごとに 2 項を 1 組として、同じ値のペアが重複せずに続く最長区間を探す。
    int answer = 0;
    for (int offset = 0; offset < 2; ++offset) {
        std::vector<bool> used(n + 1);
        auto can_push = [&](int r) {
            int i = offset + 2 * r;
            return a[i] == a[i + 1] && !used[a[i]];
        };
        auto push = [&](int r) { used[a[offset + 2 * r]] = true; };
        auto pop = [&](int l) { used[a[offset + 2 * l]] = false; };
        int pairs = max_subarray_length((n - offset) / 2, can_push, push, pop);
        answer = std::max(answer, 2 * pairs);
    }
    std::cout << answer << '\n';
}
