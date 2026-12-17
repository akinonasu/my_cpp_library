#include "math/convolution/bitwise_convolution.hpp"
#include "math/modint.hpp"

#include <bit>
#include <cassert>
#include <random>
#include <vector>

template <class T>
void check(const std::vector<T>& a, const std::vector<T>& b) {
    int n = int(a.size());
    std::vector<T> transformed(n), product(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (std::popcount(unsigned(i & j)) % 2) transformed[i] -= a[j];
            else transformed[i] += a[j];
            product[i ^ j] += a[i] * b[j];
        }
    }
    auto x = a;
    xor_transform(x);
    assert(x == transformed);
    xor_transform(x, true);
    assert(x == a);
    assert(xor_convolution(a, b) == product);
}

int main() {
    check<long>({}, {});
    check<mint>({}, {});
    check<int>({-7}, {5});
    check<long>({1, -3, 5, -7}, {1000000000, -2000000000, 3000000000, -4000000000});

    // 逆変換は整数に戻らない場合でも、奇数法では定義できる。
    std::vector<StaticModInt<15>> v{0, 1};
    xor_transform(v, true);
    assert(v[0] == 8 && v[1] == 7);

    std::mt19937 rng(367);
    for (int n = 1; n <= 128; n *= 2) {
        for (int t = 0; t < 20; ++t) {
            std::vector<long> a(n), b(n);
            for (auto& x : a) x = long(rng() % 2000001) - 1000000;
            for (auto& x : b) x = long(rng() % 2000001) - 1000000;
            check(a, b);
            check<mint>({a.begin(), a.end()}, {b.begin(), b.end()});
        }
    }
}
