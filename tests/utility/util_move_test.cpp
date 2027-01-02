#include "utility/util.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>

// util.hpp だけで移動した 9 関数を呼べることを確認する。
int main() {
    const std::vector<int> a{3, 1, 3, 2};
    assert(prefix_sums(a) == std::vector<long>({0, 3, 4, 7, 9}));
    assert(prefix_sums(std::vector<int>{}) == std::vector<long>({0}));
    assert(prefix_sums<long>(3, [](int i) { return i + 1; }) == std::vector<long>({0, 1, 3, 6}));
    assert((coordinate_compress(a) == std::pair{std::vector{2, 0, 2, 1}, std::vector{1, 2, 3}}));
    auto [ranks, values] = coordinate_compress(std::vector<int>{});
    assert(ranks.empty() && values.empty());
    assert(inverse_permutation({2, 0, 1}) == std::vector<int>({1, 2, 0}));
    assert(inverse_permutation({}).empty());
    assert(previous_greater_indices(a) == std::vector<int>({-1, 0, -1, 2}));
    assert(previous_greater_indices(std::vector<int>{1, 1}) == std::vector<int>({-1, -1}));

    static_assert(choose2(0) == 0 && choose2(1) == 0 && choose2(5) == 10);
    assert(choose2(1L << 32) == 9223372034707292160L);
    assert(lcm_at_most(6, 10, 29) == -1);
    assert(lcm_at_most(6, 10, 30) == 30);
    assert(lcm_at_most(0, 9, 0) == 0);
    const long lim = std::numeric_limits<long>::max();
    assert(lcm_at_most(lim, lim - 1, lim) == -1);

    constexpr std::uint64_t max = std::numeric_limits<std::uint64_t>::max();
    assert(kth_root_integer(max, 1) == max);
    assert(kth_root_integer(max) == 4294967295ULL);
    assert(kth_root_integer(27, 3) == 3 && kth_root_integer(26, 3) == 2);
    assert(kth_root_integer(max, 64) == 1);

    std::vector<std::tuple<long, long, long>> ranges;
    for_each_quotient(0, [&](long l, long r, long q) { ranges.emplace_back(l, r, q); });
    assert(ranges.empty());
    for_each_quotient(5, [&](long l, long r, long q) { ranges.emplace_back(l, r, q); });
    assert((ranges == std::vector<std::tuple<long, long, long>>{{1, 2, 5}, {2, 3, 2}, {3, 6, 1}}));
    static_assert(geometric_power_sum(2L, 5) == std::pair{32L, 31L});
    static_assert(geometric_power_sum(0L, 0) == std::pair{1L, 0L});
    static_assert(geometric_power_sum(1L, 7) == std::pair{1L, 7L});
}
