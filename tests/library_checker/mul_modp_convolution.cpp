#include "math/convolution/convolution.hpp"
#include "math/modint.hpp"
#include "math/prime.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int p;
    std::cin >> p;
    std::vector<mint> a(p), b(p), c(p);
    for (auto& v : a) std::cin >> v;
    for (auto& v : b) std::cin >> v;

    // 積が 0 になる組は別に数え、(0, 0) は一度だけ足す。
    for (int i = 0; i < p; ++i) c[0] += a[0] * b[i];
    for (int i = 1; i < p; ++i) c[0] += a[i] * b[0];

    // 非零元は原始根のべき順に並べると、添字の積が指数の和に変わる。
    long g = prime::primitive_root(p);
    std::vector<mint> x(p - 1), y(p - 1);
    int r = 1;
    for (int i = 0; i < p - 1; ++i) {
        x[i] = a[r];
        y[i] = b[r];
        r = int(r * g % p);
    }
    // 原始根の周期は p - 1 なので、同じ余りに戻る項を足し合わせる。
    for (mint v : convolution(x, y)) {
        c[r] += v;
        r = int(r * g % p);
    }
    for (int i = 0; i < p; ++i) std::cout << c[i] << (i + 1 == p ? '\n' : ' ');
}
