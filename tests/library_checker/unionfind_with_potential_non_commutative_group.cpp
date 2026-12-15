#include "data_structure/unionfind/group_unionfind.hpp"
#include "math/modint.hpp"

#include <array>
#include <iostream>

using Mat = std::array<mint, 4>;

Mat mul(Mat x, Mat y) {
    auto [a, b, c, d] = x;
    auto [p, q, r, s] = y;
    return {a * p + b * r, a * q + b * s, c * p + d * r, c * q + d * s};
}

Mat id() { return {1, 0, 0, 1}; }

// 入力の行列式は 1 なので、逆行列に除算は不要。
Mat inv(Mat x) { return {x[3], -x[1], -x[2], x[0]}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    GroupUnionFind<Mat, mul, id, inv> uf(n);
    while (q--) {
        int t, u, v;
        std::cin >> t >> u >> v;
        // a[u] = a[v] * x を扱うので、両方とも v, u の順で渡す。
        if (t == 0) {
            Mat x;
            for (auto& a : x) std::cin >> a;
            std::cout << uf.merge(v, u, x) << '\n';
        } else if (uf.same(u, v)) {
            auto [a, b, c, d] = uf.diff(v, u);
            std::cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
        } else {
            std::cout << -1 << '\n';
        }
    }
}
