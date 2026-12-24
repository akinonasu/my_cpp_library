#include "algorithm/prefix_sums.hpp"
#include "algorithm/cumulative_sum_nd.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <memory>
#include <random>
#include <type_traits>
#include <vector>

int main() {
    static_assert(std::is_same_v<decltype(prefix_sums(std::vector<int>{})), std::vector<long>>);
    assert((prefix_sums(std::vector<int>{}) == std::vector<long>{0}));
    assert((prefix_sums(0, [](int) { assert(false); return 0; }) == std::vector<long>{0}));
    assert((prefix_sums(std::vector<int>{-3}) == std::vector<long>{0, -3}));
    assert((prefix_sums<int>(std::vector<int>{2, -3, 7}) == std::vector<int>{0, 2, -1, 6}));
    assert((prefix_sums(std::vector<bool>{true, false, true}) == std::vector<long>{0, 1, 1, 2}));
    assert((prefix_sums(std::vector<int>{2'000'000'000, 2'000'000'000, -1}) == std::vector<long>{0, 2'000'000'000L, 4'000'000'000L, 3'999'999'999L}));
    assert((prefix_sums(std::vector<long>{std::numeric_limits<long>::max(), -1, 1}) == std::vector<long>{0, std::numeric_limits<long>::max(), std::numeric_limits<long>::max() - 1, std::numeric_limits<long>::max()}));
    auto wide = prefix_sums<__int128_t>(std::vector<long>{std::numeric_limits<long>::max(), 1});
    assert(wide.back() == __int128_t(std::numeric_limits<long>::max()) + 1);
    assert((prefix_sums<mint>(std::vector<mint>{mint(2), mint(-3), mint(7)}) == std::vector<mint>{mint(0), mint(2), mint(-1), mint(6)}));
    assert((prefix_sums<mint>(std::vector<long>{998244352, 2, -3}) == std::vector<mint>{mint(0), mint(-1), mint(1), mint(-2)}));

    CumulativeSumND<1, long> nd({3});
    std::vector<int> a{4, -7, 2};
    for (int i = 0; i < 3; ++i) nd.set({i}, a[i]);
    nd.build();
    auto pref = prefix_sums(a);
    for (int l = 0; l <= 3; ++l)
        for (int r = l; r <= 3; ++r) assert(pref[r] - pref[l] == nd.sum({l}, {r}));

    int called = 0;
    auto p = prefix_sums<int>(4, [&, count = std::make_unique<int>(0)](int i) mutable {
        assert(i == called++ && i == (*count)++);
        return i - 1;
    });
    assert(called == 4 && (p == std::vector<int>{0, -1, -1, 0, 2}));

    std::mt19937 rng(321441);
    for (int t = 0; t < 2000; ++t) {
        int n = rng() % 41;
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % 2000000001) - 1000000000;
        int next = 0;
        auto from_vector = prefix_sums(a);
        auto from_callback = prefix_sums(n, [&](int i) {
            assert(i == next++);
            return a[i];
        });
        assert(from_vector == from_callback && next == n);
        assert(int(from_vector.size()) == n + 1 && from_vector[0] == 0);
        // 全区間を元の配列から直接足して、空区間と両端を含めて照合。
        for (int l = 0; l <= n; ++l) {
            long want = 0;
            for (int r = l; r <= n; ++r) {
                assert(from_vector[r] - from_vector[l] == want);
                if (r < n) want += a[r];
            }
        }
    }

    int n = 500000;
    std::vector<int> large(n, 1000000000);
    auto all = prefix_sums(large);
    assert(int(all.size()) == n + 1);
    for (int i = 0; i <= n; ++i) assert(all[i] == long(i) * 1000000000);
    auto generated = prefix_sums(n, [](int i) { return i % 2 == 0 ? -1000000000 : 1000000000; });
    for (int i = 0; i <= n; ++i) assert(generated[i] == (i % 2 == 0 ? 0 : -1000000000));
}
