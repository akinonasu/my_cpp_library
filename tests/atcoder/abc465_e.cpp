#include "algorithm/digit_dp.hpp"
#include "math/modint.hpp"

#include <bit>
#include <iostream>
#include <string>

int main() {
    std::string n;
    std::cin >> n;

    // 状態は「使った数字の集合 × 3 + 3 で割った余り」。先頭の 0 は集合に入らない。
    constexpr int states = (1 << 10) * 3;
    auto step = [](int state, int digit) {
        int mask = state / 3 | (1 << digit);
        int rem = (state % 3 + digit) % 3;
        return mask * 3 + rem;
    };
    auto counts = digit_dp_range<mint>(1, n, states, 0, step);

    // [1, N) に含まれない N 自身を同じ遷移で加える。
    int last = 0;
    for (char c : n) last = step(last, c - '0');
    counts[last] += 1;

    mint ans = 0;
    for (int state = 0; state < states; ++state) {
        unsigned mask = state / 3;
        int matches = (state % 3 == 0) + ((mask >> 3) & 1) + (std::popcount(mask) == 3);
        if (matches == 1) ans += counts[state];
    }
    std::cout << ans << '\n';
}
