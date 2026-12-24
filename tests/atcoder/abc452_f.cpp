#include "algorithm/inversion_window.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> p(n);
    for (int& x : p) std::cin >> x;

    // 転倒数が上限以下の区間を数え、上限 k と k - 1 の差を取る。時間 O(n log n)、空間 O(n)。
    InversionWindow window(p);
    auto count_at_most = [&](long limit) {
        if (limit < 0) return 0L;
        long count = 0;
        int l = 0;
        for (int r = 1; r <= n; ++r) {
            while (window.move_to(l, r) > limit) ++l;
            // [l, r) が条件を満たせば、左端をさらに右へ動かしてもよい。
            count += r - l;
        }
        return count;
    };
    long ans = count_at_most(k);
    ans -= count_at_most(k - 1);
    std::cout << ans << '\n';
}
