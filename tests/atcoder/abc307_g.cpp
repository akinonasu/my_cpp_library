#include "algorithm/slope_trick.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;

    // 総和が負でも 0 <= r < n とし、最終形は q が n-r 個、q+1 が r 個。
    long total = std::accumulate(a.begin(), a.end(), 0L);
    int r = int((total % n + n) % n);
    long q = (total - r) / n;

    // j_i は先頭 i 個に置く q+1 の個数。初期条件 j_0=0 を罰金 n|j_0| で表す。
    // 各 j_i を [0,i] に丸めても増分 0/1 と終点 r は保たれ、各項の増加は |j_0| 以下。
    SlopeTrick dp;
    for (int i = 0; i < n; ++i) dp.add_abs(0);

    long prefix = 0;
    for (int i = 1; i <= n; ++i) {
        prefix += a[i - 1];
        dp.shift(0, 1);
        // この境界を通す量は元と目標の累積和の差。最後の項は j_n=r なら 0。
        dp.add_abs(prefix - i * q);
    }
    std::cout << dp.get(r) << '\n';
}
