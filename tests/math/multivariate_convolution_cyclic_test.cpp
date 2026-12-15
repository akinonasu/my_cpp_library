#include "math/convolution/multivariate_convolution_cyclic.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

// 各項の積について、軸ごとに直接添字を折り返す。
void check(const std::vector<int>& a, const std::vector<int>& b, const std::vector<int>& shape, int mod) {
    int n = int(a.size());
    std::vector<int> expected(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int pos = 0, stride = 1;
            for (int d : shape) {
                pos += (i / stride + j / stride) % d * stride;
                stride *= d;
            }
            long value = (expected[pos] + long(a[i]) * b[j]) % mod;
            expected[pos] = int(value < 0 ? value + mod : value);
        }
    }
    assert(multivariate_convolution_cyclic(a, b, shape, mod) == expected);
}

int main() {
    constexpr int lo = std::numeric_limits<int>::min(), hi = std::numeric_limits<int>::max();
    check({-9}, {7}, {}, 2);
    check({lo}, {hi}, {1, 1}, 13);
    check({0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 1}, {2, 3}, 7);
    check({lo, hi, lo, hi, hi, hi}, {hi, lo, lo, hi, lo, hi}, {3, 2}, hi);

    std::mt19937 rng(82635);
    std::uniform_int_distribution<int> value(lo, hi);
    auto random_case = [&](const std::vector<int>& shape, int mod) {
        int n = 1;
        for (int d : shape) n *= d;
        std::vector<int> a(n), b(n);
        for (int& x : a) x = value(rng);
        for (int& x : b) x = value(rng);
        check(a, b, shape, mod);
    };
    // 直接積と 3 素数 NTT の境界、最長軸の位置・重複、長さ 1 の軸。
    random_case({32, 3}, 97);
    random_case({1, 2, 33, 1, 3}, 67);
    random_case({2, 2, 64}, 167772161);
    random_case({33, 33}, 67);
    random_case({3, 62, 2}, hi);
    for (int p : {3, 7, 97, 211, 998244353, 1'000'000'007, hi}) {
        std::vector<int> sizes;
        for (int d = 1; d <= 12; ++d)
            if ((p - 1) % d == 0) sizes.push_back(d);
        for (int t = 0; t < 150; ++t) {
            int n = 1;
            std::vector<int> shape(t % 9);
            for (int& d : shape) {
                d = sizes[rng() % sizes.size()];
                if (n * d > 128) d = 1;
                n *= d;
            }
            random_case(shape, p);
        }
    }
}
