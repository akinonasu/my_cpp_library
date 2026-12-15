#include <cassert>
#include "math/gaussian_gcd.hpp"

int main() {
    // 小さい全入力で、全ての共通約数が求めた最大公約数を割ることを確認する。
    for (int a = -5; a <= 5; ++a) {
        for (int b = -5; b <= 5; ++b) {
            for (int c = -5; c <= 5; ++c) {
                for (int d = -5; d <= 5; ++d) {
                    auto [x, y] = gaussian_gcd({a, b}, {c, d});
                    if (a == 0 && b == 0 && c == 0 && d == 0) {
                        assert(x == 0 && y == 0);
                        continue;
                    }
                    assert(x > 0 && y >= 0);
                    // 非零の入力のノルムは高々 50。単元倍を除けばこの範囲だけでよい。
                    for (int u = 1; u <= 7; ++u) {
                        for (int v = 0; v <= 7; ++v) {
                            int n = u * u + v * v;
                            auto divides = [&](long s, long t) { return (s * u + t * v) % n == 0 && (t * u - s * v) % n == 0; };
                            assert(divides(x, y) == (divides(a, b) && divides(c, d)));
                        }
                    }
                }
            }
        }
    }

    constexpr long m = 1'000'000'000'000'000'000L;
    assert(gaussian_gcd({-m, -m}, {m, -m}) == std::make_pair(m, m));
    assert(gaussian_gcd({0, -m}, {0, 0}) == std::make_pair(m, 0L));
    assert(gaussian_gcd({m, m}, {m, m - 1}) == std::make_pair(1L, 0L));
}
