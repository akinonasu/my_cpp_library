#include "algorithm/weighted_absolute_sums.hpp"

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <random>
#include <vector>

void check(const std::vector<long>& w) {
    auto result = weighted_absolute_sums(w);
    assert(result.size() == w.size());
    int n = int(w.size());
    for (int i = 0; i < n; ++i) {
        __int128_t want = 0;
        for (int j = 0; j < n; ++j) want += __int128_t(w[j]) * std::abs(i - j);
        assert(result[i] == want);
    }
}

int main() {
    check({});
    check({-3});
    check({0, 0, 0});
    check({3, -5, 8, -2});
    constexpr long lo = std::numeric_limits<long>::min();
    constexpr long hi = std::numeric_limits<long>::max();
    check({lo, hi});
    check({hi, hi});
    check({lo, lo});
    // 重みと位置の積は long を超えるが、各位置の距離和は収まる。
    check({0, -hi, hi, 0});

    std::mt19937 rng(476);
    for (int it = 0; it < 500; ++it) {
        std::vector<long> w(rng() % 40);
        for (auto& x : w) x = int(rng() % 201) - 100;
        check(w);
    }
}
