// 独自の予想練習問題・ライブラリ展開済み。実際のABC490の問題ではありません。
// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/radio_towers
#include <algorithm>
#include <iostream>
#include <vector>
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


// ABC490 G を想定した独自の練習問題。実際のコンテスト問題ではない。
void solve() {
    int n;
    long l_max, s;
    std::cin >> n >> l_max >> s;
    std::vector<long> u(n);
    for (auto& x : u) std::cin >> x;
    std::sort(u.begin(), u.end());

    // 青塔 a, b (a < b) のうち b のほうが近くなる最初の整数 x。
    auto first_right = [](long a, long b) {
        return (a + b) / 2 + 1;
    };
    // x が [l,r) の列で、青塔 x0 を最近傍としたときの赤の担当点数。
    auto count = [&](long x0, long l, long r) {
        long a = 2 * (s - x0);
        long b = l_max * l_max + x0 * x0 - s * s;
        return (r - l) + floor_sum(r - l, 2 * l_max, a, b + a * l);
    };

    long base = 0, best_gain = 0;
    for (int i = 0; i < n; ++i) {
        long l = i == 0 ? 0 : first_right(u[i - 1], u[i]);
        long r = i + 1 == n ? l_max + 1 : first_right(u[i], u[i + 1]);
        long before = count(u[i], l, r);
        base += before;

        // 青塔 i の休止で変わるのは、青塔 i が青い塔の中で最近傍だった列だけ。
        long after;
        if (i == 0) {
            after = count(u[i + 1], l, r);
        } else if (i + 1 == n) {
            after = count(u[i - 1], l, r);
        } else {
            long mid = first_right(u[i - 1], u[i + 1]);
            after = count(u[i - 1], l, mid) + count(u[i + 1], mid, r);
        }
        best_gain = std::max(best_gain, after - before);
    }
    std::cout << base + best_gain << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    solve();
}
