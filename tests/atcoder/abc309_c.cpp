#include "data_structure/fast_ordered_map.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    FastOrderedMap<int, long> decrease;
    long total = 0;
    for (int i = 0; i < n; ++i) {
        int a, b;
        std::cin >> a >> b;
        total += b;
        decrease[a + 1] += b;
    }

    // 同じ日に減る錠数をまとめておき、日付の昇順で変化がある日だけ調べる。
    int ans = 1;
    for (const auto& [day, amount] : decrease) {
        if (total <= k) break;
        total -= amount;
        ans = day;
    }
    std::cout << ans << '\n';
}
