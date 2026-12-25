// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/kth_pack_sum
// 事前作成した架空の練習問題。出典: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/kth_pack_sum
#include "math/floor_sum.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>

long kth_pack_sum(long a, long b, long k) {
    long period = b / std::gcd(a, b);
    auto count_le = [&](long t) {
        // A パックを x 個 (0 <= x < B/g) に限れば、各合計を一度だけ数える。
        long n = std::min(period, t / a + 1);
        return n + floor_sum(n, b, -a, t);
    };

    long ng = -1, ok = std::min(a, b) * (k - 1);
    while (ok - ng > 1) {
        long mid = std::midpoint(ng, ok);
        if (count_le(mid) >= k) ok = mid;
        else ng = mid;
    }
    return ok;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        long a, b, k;
        std::cin >> a >> b >> k;
        std::cout << kth_pack_sum(a, b, k) << '\n';
    }
}
