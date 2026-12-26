// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/periodic_gates
#include <cstdint>
#include <iostream>
#include "math/count_mod_less.hpp"
#include "math/ext_gcd.hpp"

// ABC490 G を想定した独自の練習問題。実際のコンテスト問題ではない。
void solve() {
    long a_mod, u, v, m, w, z, l, r, h, k;
    std::cin >> a_mod >> u >> v;
    std::cin >> m >> w >> z >> l >> r;
    std::cin >> h >> k;

    auto [t0, d] = linear_congruence(u, v, a_mod);
    if (t0 == -1 || t0 > h) {
        std::cout << -1 << '\n';
        return;
    }

    // ゲート1が開く時刻は t0 + d*i (0 <= i < n)。
    long n = (h - t0) / d + 1;
    long a = long(__int128_t(w) * d % m);
    long b = long((__int128_t(w) * t0 + z) % m);
    auto count = [&](long len) {
        return count_mod_less(len, m, a, b, r) - count_mod_less(len, m, a, b, l);
    };
    if (count(n) < k) {
        std::cout << -1 << '\n';
        return;
    }

    // 先頭 len 個に k 個以上含まれる最小の len を探す。
    long ng = 0, ok = n;
    while (ok - ng > 1) {
        long mid = ng + (ok - ng) / 2;
        if (count(mid) >= k) ok = mid;
        else ng = mid;
    }
    std::cout << t0 + d * (ok - 1) << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) solve();
}
