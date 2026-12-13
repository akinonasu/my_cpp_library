#include "math/convolution/min_plus_convolution.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

std::vector<long> brute(const std::vector<long>& a, const std::vector<long>& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<long> c(a.size() + b.size() - 1, std::numeric_limits<long>::max());
    for (int i = 0; i < int(a.size()); ++i)
        for (int j = 0; j < int(b.size()); ++j) {
            auto x = __int128_t(a[i]) + b[j];
            if (x < c[i + j]) c[i + j] = long(x);
        }
    return c;
}

void check_linear(const std::vector<long>& a, const std::vector<long>& b) {
    auto c = brute(a, b);
    assert(min_plus_convolution_convex_arbitrary(a, b) == c);
    assert(min_plus_convolution_convex_convex(a, b) == c);
    assert(min_plus_convolution_concave_arbitrary(a, b) == c);
}

int main() {
    check_linear({}, {});
    check_linear({}, {3, 4});
    check_linear({2}, {});
    check_linear({-4}, {5});
    check_linear({2, 2, 2}, {5, 5, 5, 5, 5, 5, 5});
    check_linear({9, 6, 3, 0}, {7, 4, 1});
    // 隣接差・最適でない候補・ブロック内だけの最小値は long の範囲を超えてもよい。
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check_linear({hi, lo}, {0, 1});
    check_linear({lo, hi}, {1, 0});
    check_linear({0, 1}, {hi, lo});
    assert(min_plus_convolution_concave_arbitrary({0, 1}, {0, hi, 0}) == brute({0, 1}, {0, hi, 0}));

    std::mt19937 rng(20261214);
    auto convex = [&](int n) {
        std::vector<long> a(n);
        for (long& x : a) x = int(rng() % 9) - 4;
        std::sort(a.begin(), a.end());
        for (int i = 1; i < n; ++i) a[i] += a[i - 1];
        return a;
    };
    for (int it = 0; it < 6000; ++it) {
        int n = int(rng() % 40), m = int(rng() % 85);
        auto a = convex(n), b = convex(m);
        auto c = brute(a, b);
        assert(min_plus_convolution_convex_convex(a, b) == c);
        assert(min_plus_convolution_convex_arbitrary(a, b) == c);
        for (long& x : b) x = int(rng() % 101) - 50;
        assert(min_plus_convolution_convex_arbitrary(a, b) == brute(a, b));
        for (long& x : a) x = -x;
        assert(min_plus_convolution_concave_arbitrary(a, b) == brute(a, b));
    }

    constexpr int n = 1 << 19;
    std::vector<long> a(n), b(n);
    for (int i = 0; i < n; ++i) a[i] = i, b[i] = 2 * i;
    auto c = min_plus_convolution_convex_convex(a, b);
    assert(int(c.size()) == 2 * n - 1);
    for (int k = 0; k < 2 * n - 1; ++k) assert(c[k] == k + std::max(0, k + 1 - n));
    for (int i = 0; i < n; ++i) b[i] = i + i % 2;
    c = min_plus_convolution_convex_arbitrary(a, b);
    assert(int(c.size()) == 2 * n - 1);
    for (int k = 0; k < 2 * n - 1; ++k) assert(c[k] == k + (k == 2 * n - 2));
    assert(min_plus_convolution_concave_arbitrary(a, b) == c);
}
