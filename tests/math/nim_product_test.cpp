#include "math/nim_product.hpp"

#include <cassert>
#include <cstdint>
#include <random>

int main() {
    // 定義の mex で小さい積を独立に求める。64 未満の積は 8 ビット体に含まれる。
    int prod[64][64]{};
    for (int a = 0; a < 64; ++a) {
        for (int b = 0; b < 64; ++b) {
            bool seen[256]{};
            for (int i = 0; i < a; ++i) {
                for (int j = 0; j < b; ++j) seen[prod[i][b] ^ prod[a][j] ^ prod[i][j]] = true;
            }
            while (seen[prod[a][b]]) ++prod[a][b];
            assert(nim_product(a, b) == std::uint64_t(prod[a][b]));
        }
    }

    using U = std::uint64_t;
    for (int k = 1; k <= 32; k *= 2) {
        U x = U(1) << k;
        assert(nim_product(x, x) == (x ^ (x / 2)));
        assert(nim_product(x, x - 1) == x * (x - 1));
    }
    std::mt19937_64 rng(20261215);
    for (int i = 0; i < 10000; ++i) {
        U a = i == 0 ? ~U(0) : rng(), b = rng(), c = rng();
        assert(nim_product(a, 0) == 0 && nim_product(a, 1) == a);
        assert(nim_product(a, b) == nim_product(b, a));
        assert(nim_product(a, b ^ c) == (nim_product(a, b) ^ nim_product(a, c)));
        assert(nim_product(nim_product(a, b), c) == nim_product(a, nim_product(b, c)));
        if (i < 100 && a != 0) {
            // 非零元を 2^64 - 1 乗すると 1。
            U p = 1;
            for (int j = 0; j < 64; ++j) p = nim_product(nim_product(p, p), a);
            assert(p == 1);
        }
    }
}
