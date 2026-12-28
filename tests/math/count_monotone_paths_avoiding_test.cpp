#include "math/count_monotone_paths_avoiding.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

template <class Mint>
void check(int h, int w, const std::vector<std::pair<int, int>>& blocked) {
    std::vector<std::vector<char>> wall(h, std::vector<char>(w));
    for (auto [r, c] : blocked) wall[r][c] = true;
    std::vector<Mint> dp(w);
    dp[0] = 1;
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (wall[r][c]) dp[c] = 0;
            else if (c > 0) dp[c] += dp[c - 1];
        }
    }
    assert(count_monotone_paths_avoiding<Mint>(h, w, blocked) == dp.back());
}

int main() {
    using M = mint1000000007;
    long cases = 0;
    for (int h = 1; h <= 4; ++h) {
        for (int w = 1; w <= 4; ++w) {
            for (int mask = 0; mask < (1 << (h * w)); ++mask) {
                std::vector<std::pair<int, int>> blocked;
                for (int i = 0; i < h * w; ++i)
                    if (mask >> i & 1) blocked.emplace_back(i / w, i % w);
                check<M>(h, w, blocked);
                check<StaticModInt<7>>(h, w, blocked);
                cases += 2;
            }
        }
    }

    using D = DynamicModInt<19>;
    D::set_mod(29);
    std::mt19937 rng(934082);
    for (int rep = 0; rep < 10000; ++rep) {
        int h = 1 + rng() % 12, w = 1 + rng() % 12;
        int b = rng() % (h * w + 10);
        std::vector<std::pair<int, int>> blocked;
        for (int i = 0; i < b; ++i) {
            int r = rng() % h, c = rng() % w;
            blocked.emplace_back(r, c);
            if (rng() % 3 == 0) blocked.emplace_back(r, c);
        }
        std::shuffle(blocked.begin(), blocked.end(), rng);
        check<M>(h, w, blocked);
        check<D>(h, w, blocked);
        cases += 2;
    }
    check<StaticModInt<2>>(1, 1, {});
    check<StaticModInt<2>>(1, 2, {});
    check<StaticModInt<2>>(2, 1, {{1, 0}, {1, 0}});

    // 公式 EDPC Y の最大座標例と、壁3000個が互いに到達可能な細長い盤面。
    assert(count_monotone_paths_avoiding<M>(100000, 100000, {{49999, 49999}}) == 123445622);
    std::vector<std::pair<int, int>> blocked;
    for (int c = 70000; c < 73000; ++c) blocked.emplace_back(0, c);
    assert(count_monotone_paths_avoiding<M>(2, 100000, blocked) == 70000);
    for (auto& [r, c] : blocked) std::swap(r, c);
    assert(count_monotone_paths_avoiding<M>(100000, 2, blocked) == 70000);
    std::cout << "count_monotone_paths_avoiding: " << cases + 6 << " cases\n";
}
