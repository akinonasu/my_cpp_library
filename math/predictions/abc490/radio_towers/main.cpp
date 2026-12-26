// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/radio_towers
#include <algorithm>
#include <iostream>
#include <vector>
#include "math/floor_sum.hpp"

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
