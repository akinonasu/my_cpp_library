#pragma once
#include <cstdint>
#include <utility>

// ガウス整数 {実部, 虚部} の最大公約数。各成分の絶対値の最大値を C <= 10^18 とする。
// 両方 0 なら {0, 0}、それ以外は実部が正・虚部が非負のものを返す。
// 時間 O(log(C+2))、追加空間 O(1)。
inline std::pair<long, long> gaussian_gcd(std::pair<long, long> x, std::pair<long, long> y) {
    while (y.first || y.second) {
        auto [a, b] = x;
        auto [c, d] = y;
        __int128_t norm = __int128_t(c) * c + __int128_t(d) * d;
        // x/y の実部・虚部をそれぞれ最近整数に丸めると、余りのノルムは高々 norm/2。
        auto nearest = [norm](__int128_t n) { return (n + (n < 0 ? -norm : norm) / 2) / norm; };
        auto u = nearest(__int128_t(a) * c + __int128_t(b) * d);
        auto v = nearest(__int128_t(b) * c - __int128_t(a) * d);
        x = y;
        y = {long(a - u * c + v * d), long(b - u * d - v * c)};
    }
    if (x.first == 0 && x.second == 0) return x;
    while (x.first <= 0 || x.second < 0) x = {x.second, -x.first};
    return x;
}
