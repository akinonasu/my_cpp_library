#include "data_structure/k_smallest_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    long h;
    std::cin >> n >> m >> h;
    std::vector<long> damage(m);
    std::vector<int> ans(m + 1, n);
    KLargestSum blocked(0);
    long total = 0;
    for (int i = 0; i < n; ++i) {
        long a;
        int b;
        std::cin >> a >> b;
        --b;
        total += a;
        if (damage[b] > 0) blocked.erase(damage[b]);
        damage[b] += a;
        blocked.insert(damage[b]);

        // タイプ別累計の上位 k 個を防いでも体力が尽きるなら、k 個で倒せるのは直前まで。
        // 直前の装備に今回のタイプを追加すれば足りるので、必要個数は一度に 1 しか増えない。
        if (total - blocked.sum() >= h) {
            ans[blocked.k()] = i;
            blocked.set_k(blocked.k() + 1);
        }
    }
    for (int k = 0; k <= m; ++k) std::cout << ans[k] << (k == m ? '\n' : ' ');
}
