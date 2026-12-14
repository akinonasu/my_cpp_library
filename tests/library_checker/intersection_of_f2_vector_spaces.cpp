#include "math/xor_basis.hpp"

#include <iostream>

// 上位・下位を 30 bit ずつ使い、(x,x) と (y,0) を挿入する。
// 上位が 0 の部分空間は (0,z), z ∈ X∩Y。最上位ビットが下位側にある基底だけで張れる。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        XorBasis64 space;
        int n, m;
        std::cin >> n;
        for (int i = 0; i < n; ++i) {
            long x;
            std::cin >> x;
            space.insert((x << 30) | x);
        }
        std::cin >> m;
        for (int i = 0; i < m; ++i) {
            long y;
            std::cin >> y;
            space.insert(y << 30);
        }
        int k = 0;
        for (int i = 0; i < 30; ++i) k += space.basis[i] != 0;
        std::cout << k;
        for (int i = 0; i < 30; ++i)
            if (space.basis[i]) std::cout << ' ' << space.basis[i];
        std::cout << '\n';
    }
}
