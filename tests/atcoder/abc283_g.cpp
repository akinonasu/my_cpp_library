#include "math/xor_basis.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long l, r;
    std::cin >> n >> l >> r;
    XorBasis64 basis;
    for (int i = 0; i < n; ++i) {
        long x;
        std::cin >> x;
        basis.insert(x);
    }

    // 1 件なら kth_smallest(k)。連続する順位を求めるので、基底の簡約は 1 回で済ませる。
    // 簡約後は各基底の最高ビットが他の基底では 0 で、低い順に並ぶ。
    // したがって選択マスクの大小と XOR の大小が一致する。空列の 0 が 1 番目。
    auto reduced = basis.get_reduced_basis();
    for (long k = l; k <= r; ++k) {
        long value = 0;
        for (int i = 0; i < basis.rank(); ++i) {
            if (((k - 1) >> i) & 1) value ^= reduced[i];
        }
        if (k > l) std::cout << ' ';
        std::cout << value;
    }
    std::cout << '\n';
}
