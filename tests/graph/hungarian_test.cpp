#include "graph/matching/hungarian.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<long>>;

void check(const Matrix& cost) {
    int h = int(cost.size()), w = h ? int(cost[0].size()) : 0;
    auto [sum, mate] = hungarian(cost);
    assert(int(mate.size()) == h);
    std::vector<char> seen(w);
    __int128_t actual = 0;
    int count = 0;
    for (int i = 0; i < h; ++i) {
        int j = mate[i];
        if (j == -1) continue;
        assert(0 <= j && j < w && !seen[j]);
        seen[j] = true;
        ++count;
        actual += cost[i][j];
    }
    assert(count == std::min(h, w) && sum == actual);

    // 足りない側に費用 0 のダミーを追加し、全順列を試す。
    std::vector<int> p(std::max(h, w));
    std::iota(p.begin(), p.end(), 0);
    do {
        __int128_t candidate = 0;
        for (int i = 0; i < h; ++i) {
            if (p[i] < w) candidate += cost[i][p[i]];
        }
        assert(sum <= candidate);
    } while (std::next_permutation(p.begin(), p.end()));
}

int main() {
    check({});
    check({{}, {}, {}});
    check({{LONG_MIN}});
    check({{LONG_MAX, LONG_MAX}, {LONG_MAX, LONG_MAX}});
    check({{LONG_MIN, LONG_MIN}, {LONG_MIN, LONG_MIN}});
    check({{LONG_MIN, LONG_MAX}, {LONG_MIN, LONG_MAX}});
    check({{1, 0}, {0, 1}, {-1, -1}});
    check({{4, -2, 1}, {3, 0, 5}});

    std::mt19937 rng(59013);
    for (int rep = 0; rep < 2000; ++rep) {
        int h = 1 + int(rng() % 7), w = 1 + int(rng() % 7);
        Matrix cost(h, std::vector<long>(w));
        for (auto& row : cost) {
            for (long& x : row) {
                x = long(rng() % 23) - 11;
                if (rep % 3 == 0) x = x < 0 ? LONG_MIN - x : LONG_MAX - x;
            }
        }
        check(cost);
    }
    // 高さの大きい表でも転置コピーや正方形への拡張は不要。
    Matrix tall(100000, {1, 1});
    tall[8888][0] = -5;
    tall.back()[1] = -7;
    auto [sum, mate] = hungarian(tall);
    assert(sum == -12 && mate[8888] == 0 && mate.back() == 1);
}
