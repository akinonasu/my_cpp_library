#include "math/convolution/convolution_large.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;
std::vector<int> naive(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> c(a.size() + b.size() - 1);
    for (int i = 0; i < int(a.size()); ++i) {
        for (int j = 0; j < int(b.size()); ++j) {
            int x = int((long(a[i]) * b[j] + c[i + j]) % mod);
            c[i + j] = x < 0 ? x + mod : x;
        }
    }
    return c;
}
} // namespace
int main() {
    assert(convolution_large({}, {1}).empty());
    assert(convolution_large({1}, {}).empty());
    assert(convolution_large({-1}, {1}) == std::vector<int>{mod - 1});
    assert(convolution_large({INT_MIN, INT_MAX}, {INT_MAX, INT_MIN}) == naive({INT_MIN, INT_MAX}, {INT_MAX, INT_MIN}));
    std::mt19937 rng(71312);
    // 小さな入力でも 2 列と 4 列への分解を試し、末尾の端数も網羅する。
    for (int n = 1; n <= 32; ++n) {
        for (int m = 1; m <= 32; ++m) {
            std::vector<int> a(n), b(m);
            for (int& x : a) x = int(rng());
            for (int& x : b) x = int(rng());
            auto expected = naive(a, b);
            assert(convolution_large(a, b) == expected);
            assert(internal::large_convolution::multiply<2>(a, b) == expected);
            assert(internal::large_convolution::multiply<4>(a, b) == expected);
        }
    }
    // キャッシュ分割の境界をまたぐ変換と、列をまたぐ繰り上がりを疎な片側入力で確かめる。
    constexpr int block = 1 << 14;
    std::vector<int> a(4 * block), b(3 * block + 1), expected(a.size() + b.size() - 1);
    for (int& x : a) x = int(rng() % mod);
    for (int j : {0, block - 1, block, 2 * block - 1, 3 * block}) {
        b[j] = int(rng() % mod);
        for (int i = 0; i < int(a.size()); ++i) expected[i + j] = int((expected[i + j] + long(a[i]) * b[j]) % mod);
    }
    assert(convolution_large(a, b) == expected);
    assert(internal::large_convolution::multiply<2>(a, b) == expected);
    assert(internal::large_convolution::multiply<4>(a, b) == expected);
}
