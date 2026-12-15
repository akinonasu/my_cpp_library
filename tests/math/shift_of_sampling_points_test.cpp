#include <cassert>
#include <climits>
#include <random>
#include <vector>
#include "math/modint.hpp"
#include "math/modint_fast.hpp"
#include "math/polynomial/shift_of_sampling_points.hpp"

int main() {
    assert(shift_of_sampling_points({}, 9, 3) == std::vector<int>(3));
    assert(shift_of_sampling_points({1, 3}, 0, 0).empty());
    assert(shift_of_sampling_points({-1}, LONG_MIN, 3) == std::vector<int>(3, 998244352));
    assert((shift_of_sampling_points({0, 1, 4}, -1, 5) == std::vector<int>{1, 0, 1, 4, 9}));
    assert((shift_of_sampling_points({0, 1, 4}, 1, 2) == std::vector<int>{1, 4}));

    // 係数から直接評価し、法の折り返し・既知の標本点・変換長の境界を確認する。
    std::mt19937 rng(53951);
    for (int n : {1, 2, 3, 15, 16, 17, 31, 32, 33, 63, 64, 65}) {
        std::vector<mint> a(n), y(n);
        for (auto& x : a) x = rng();
        auto eval = [&](mint x) {
            mint s = 0;
            for (int i = n - 1; i >= 0; --i) s = s * x + a[i];
            return s;
        };
        for (int i = 0; i < n; ++i) y[i] = eval(i);
        for (int m : {1, n, n + 1, n + 2, 2 * n + 3}) {
            for (long c : {LONG_MIN, -long(m), 1L - m, -1L, 0L, n - 1L, long(n), 998244352L, LONG_MAX, long(rng())}) {
                auto ans = shift_of_sampling_points(y, mint(c), m);
                assert(int(ans.size()) == m);
                for (int i = 0; i < m; ++i) assert(ans[i] == eval(mint(c) + i));
            }
        }
    }

    std::vector<long> y = {LONG_MIN, -1, LONG_MAX};
    auto fast = shift_of_sampling_points(std::vector<fps_mint>(y.begin(), y.end()), fps_mint(-3), 8);
    auto ans = shift_of_sampling_points(y, -3, 8);
    for (int i = 0; i < 8; ++i) assert(ans[i] == long(fast[i].val()));
    for (int i = 0; i < 3; ++i) assert(ans[3 + i] == long(mint(y[i]).val()));
}
