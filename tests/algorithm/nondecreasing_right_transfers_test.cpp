#include "algorithm/nondecreasing_right_transfers.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

void check(const std::vector<long>& a, __int128_t expected, const std::vector<long>& target) {
    auto [cost, b] = nondecreasing_right_transfers(a);
    assert(cost == expected && b == target);
}

// 小さい列では、返された回数以下になる隣接境界ごとの移動量を全列挙。
void brute(const std::vector<long>& a) {
    auto [cost, b] = nondecreasing_right_transfers(a);
    assert(cost >= 0 && cost <= 100);
    assert(b.size() == a.size() && std::is_sorted(b.begin(), b.end()));
    int n = int(a.size());
    std::vector<long> cur(n);
    bool found = false;
    auto dfs = [&](auto& self, int i, int incoming, int budget) -> void {
        int limit = i == n - 1 ? 0 : budget;
        for (int out = 0; out <= limit; ++out) {
            cur[i] = a[i] + incoming - out;
            if (i && cur[i] < cur[i - 1]) break;
            if (i == n - 1) {
                assert(budget == 0 && cur == b);
                found = true;
            } else {
                self(self, i + 1, out, budget - out);
            }
        }
    };
    dfs(dfs, 0, 0, int(cost));
    assert(found);
}

int main() {
    check({}, 0, {});
    check({0, -2, -2}, 3, {-2, -1, -1});
    // 平均だけなら昇順の 2 ブロックでも、整数に均した後の境界は逆転し得る。
    check({1, 0, 0, 0, 1, 1, 1, 0}, 7, {0, 0, 0, 0, 1, 1, 1, 1});
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check({lo, lo, hi, hi}, 0, {lo, lo, hi, hi});
    check({hi, hi, lo, lo}, __int128_t(1) << 65, {-1, -1, 0, 0});
    check({lo + 1, lo, lo}, 2, {lo, lo, lo + 1});
    check({hi, hi, hi - 1}, 2, {hi - 1, hi, hi});

    int count = 1;
    for (int n = 1; n <= 6; ++n) {
        count *= 5;
        for (int mask = 0; mask < count; ++mask) {
            int code = mask;
            std::vector<long> a(n);
            for (long& x : a) {
                x = code % 5 - 2;
                code /= 5;
            }
            brute(a);
        }
    }
}
