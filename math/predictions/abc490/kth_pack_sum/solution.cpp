// 独自の予想練習問題・ライブラリ展開済み。実際のABC490の問題ではありません。
// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/kth_pack_sum
// 事前作成した架空の練習問題。出典: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/kth_pack_sum
// --- math/floor_sum.hpp ---
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>

// i ∈ [0, n) について floor((a*i + b) / m) の総和を返す。n = 0 なら 0。
// n >= 0、m > 0、答えが long に収まること。a, b は負でもよい。
// 時間 O(log(m+1))、追加空間 O(1)。
inline long floor_sum(long n, long m, long a, long b) {
    assert(n >= 0 && m > 0);
    __int128_t ans = 0;
    while (true) {
        // 負の値も含め、a と b を [0, m) に正規化する。
        long qa = a / m, qb = b / m;
        a %= m;
        b %= m;
        if (a < 0) a += m, --qa;
        if (b < 0) b += m, --qb;
        ans += __int128_t(n) * (n - 1) / 2 * qa;
        ans += __int128_t(n) * qb;
        __int128_t y = __int128_t(a) * n + b;
        if (y < m) break;
        // 格子点をもう一方の軸から数え直す。
        n = long(y / m);
        b = long(y % m);
        std::swap(a, m);
    }
    assert(std::numeric_limits<long>::min() <= ans && ans <= std::numeric_limits<long>::max());
    return long(ans);
}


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
