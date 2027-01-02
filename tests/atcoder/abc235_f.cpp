#include "algorithm/digit_dp.hpp"
#include "math/modint.hpp"

#include <array>
#include <iostream>
#include <string>
#include <vector>

struct Counts {
    mint ways = 0, sum = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string n;
    int m;
    std::cin >> n >> m;
    std::array<int, 10> bit{};
    for (int i = 0; i < m; ++i) {
        int c;
        std::cin >> c;
        bit[c] = 1 << i;
    }
    int unstarted = 1 << m;
    std::vector<Counts> empty(unstarted + 1), init = empty;
    init[unstarted].ways = 1;
    auto result = digit_dp_fold(1, n, init, empty, [&](const auto& cur, auto& next, int d, int) {
        for (int mask = 0; mask <= unstarted; ++mask) {
            auto [ways, sum] = cur[mask];
            if (ways == 0 && sum == 0) continue;
            int to = mask == unstarted ? (d == 0 ? unstarted : bit[d]) : (mask | bit[d]);
            next[to].ways += ways;
            // 末尾に d を付ける全経路の値の和。0 埋めの桁は出現フラグを立てない。
            next[to].sum += sum * 10 + ways * d;
        }
    });
    // digit_dp_fold は [1,N) を数えるため、N 自体は条件を確認して足す。
    int mask = 0;
    mint value = 0;
    for (char c : n) {
        mask |= bit[c - '0'];
        value = value * 10 + (c - '0');
    }
    std::cout << (result[unstarted - 1].sum + (mask == unstarted - 1 ? value : mint(0))).val() << '\n';
}
