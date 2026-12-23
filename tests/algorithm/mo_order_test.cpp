#include "algorithm/mo.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

template <class T>
void check_order(const std::vector<std::pair<T, T>>& points, long w) {
    // 負数の床除算と降順キーの符号反転を 128 bit の別計算にして、端値も照合する。
    std::vector<std::tuple<__int128_t, __int128_t, int>> keys;
    for (int i = 0; i < int(points.size()); ++i) {
        auto [x, y] = points[i];
        __int128_t a = x, b = y;
        __int128_t block = a < 0 ? -((-a + w - 1) / w) : a / w;
        keys.emplace_back(block, block % 2 == 0 ? b : -b, i);
    }
    std::sort(keys.begin(), keys.end());
    auto order = mo_order(points, w);
    assert(order.size() == keys.size());
    for (int i = 0; i < int(order.size()); ++i) assert(order[i] == std::get<2>(keys[i]));
}

int main() {
    check_order<int>({}, 1);
    check_order<int>({{0, 0}}, 1);
    // 同じ帯・同じ y は x ではなく元の添字で決める。重複点も落とさない。
    const std::vector<std::pair<int, int>> ties{{-1, 1}, {-2, 2}, {-2, 1}, {0, 1}, {1, 0}, {0, 1}};
    assert((mo_order(ties, 2) == std::vector<int>{1, 0, 2, 4, 3, 5}));

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    std::vector<std::pair<long, long>> points;
    for (long x : {lo, lo + 1, -5L, -3L, -1L, 0L, 4L, hi - 1, hi}) {
        for (long y : {lo, -1L, 0L, hi}) points.emplace_back(x, y);
    }
    for (long w : {1L, 2L, 3L, hi - 1, hi}) check_order(points, w);
    check_order<int>({{std::numeric_limits<int>::min(), 3}, {-1, 2}, {0, 0}}, hi);

    std::mt19937_64 rng(448);
    for (int rep = 0; rep < 1000; ++rep) {
        points.resize(rng() % 65);
        for (auto& [x, y] : points) {
            x = (rep % 2 == 0 ? long(rng() % 13) - 6 : std::bit_cast<long>(rng()));
            y = (rep % 3 == 0 ? long(rng() % 9) - 4 : std::bit_cast<long>(rng()));
        }
        long w = rep % 2 == 0 ? 1 + long(rng() % 12) : 1 + long(rng() % hi);
        check_order(points, w);
    }
}
