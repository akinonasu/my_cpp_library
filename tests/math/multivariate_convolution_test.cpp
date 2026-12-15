#include "math/convolution/multivariate_convolution.hpp"

#include <bit>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

// 軸ごとに次数の和を直接調べ、どこかの上限を超えた項は捨てる。
void check(const std::vector<int>& shape, const std::vector<int>& a, const std::vector<int>& b) {
    constexpr int mod = 998244353;
    int n = int(a.size());
    std::vector<int> expected(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int x = i, y = j;
            bool keep = true;
            for (int d : shape) {
                if (x % d + y % d >= d) keep = false;
                x /= d;
                y /= d;
            }
            if (keep) expected[i + j] = int(((expected[i + j] + long(a[i]) * b[j]) % mod + mod) % mod);
        }
    }
    assert(multivariate_convolution(a, b, shape) == expected);
}

int main() {
    check({}, {-5}, {3});
    check({1, 1}, {std::numeric_limits<int>::min()}, {std::numeric_limits<int>::max()});
    check({2, 3}, {0, 1, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0});
    std::mt19937 rng(1547);
    std::uniform_int_distribution<int> value(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
    for (int t = 0; t < 500; ++t) {
        int n = 1;
        std::vector<int> shape(t % 8);
        for (int& d : shape) {
            d = 1 + int(rng() % 5);
            if (n * d > 120) d = 1;
            n *= d;
        }
        std::vector<int> a(n), b(n);
        for (int& x : a) x = value(rng);
        for (int& x : b) x = value(rng);
        check(shape, a, b);
    }
    // 長さ 3, 4 の軸が中央にある場合と、複数軸を NTT に戻す境目。
    for (auto shape : {std::vector{2, 3, 2}, std::vector{2, 4, 2}, std::vector{2, 3, 3, 2}}) {
        int n = 1;
        for (int d : shape) n *= d;
        std::vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) {
            a[i] = i + 2;
            b[i] = i * i - 3;
        }
        check(shape, a, b);
    }
    // 2 を底とする分岐では各ビットを左右どちらへ配るかの 2 通り。
    std::vector<int> ones(1 << 12, 1);
    auto c = multivariate_convolution(ones, ones, std::vector<int>(12, 2));
    for (int i = 0; i < int(c.size()); ++i) assert(c[i] == (1 << std::popcount(unsigned(i))));
}
